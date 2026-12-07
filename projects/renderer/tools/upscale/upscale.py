#!/usr/bin/env python3
"""Upscale bt_texdump PNG exports with spandrel-compatible 2x/4x models."""
from __future__ import annotations

import argparse
import json
import logging
from pathlib import Path
import sys
import time
from typing import Any

import numpy as np
from PIL import Image
from scipy.ndimage import distance_transform_edt
import torch

LOG = logging.getLogger("upscale")
PAD = 96  # source pixels: covers the approximately 92-pixel RRDB receptive radius


def choose_device(requested: str) -> torch.device:
    if requested != "auto":
        device = torch.device(requested)
        if device.type == "cuda" and not torch.cuda.is_available():
            raise RuntimeError("CUDA was requested but is not available")
        if device.type == "mps" and not (hasattr(torch.backends, "mps") and torch.backends.mps.is_available()):
            raise RuntimeError("MPS was requested but is not available")
        return device
    if torch.cuda.is_available():
        return torch.device("cuda")
    if hasattr(torch.backends, "mps") and torch.backends.mps.is_available():
        return torch.device("mps")
    return torch.device("cpu")


def pad_axis(array: np.ndarray, amount: int, mode: str, axis: int) -> np.ndarray:
    if mode == "wrap":
        return np.pad(array, [(amount, amount) if i == axis else (0, 0) for i in range(array.ndim)], mode="wrap")
    if mode == "mirror":
        return np.pad(array, [(amount, amount) if i == axis else (0, 0) for i in range(array.ndim)], mode="symmetric")
    if mode == "clamp":
        return np.pad(array, [(amount, amount) if i == axis else (0, 0) for i in range(array.ndim)], mode="edge")
    raise ValueError(f"unknown tile mode {mode!r}; expected wrap, mirror or clamp")


def pad_image(rgb: np.ndarray, wrap_s: str, wrap_t: str, amount: int = PAD) -> np.ndarray:
    # Array axes are (y, x, channel), matching manifest T then S.
    return pad_axis(pad_axis(rgb, amount, wrap_s, 1), amount, wrap_t, 0)


def bleed_transparent(rgb: np.ndarray, alpha: np.ndarray) -> np.ndarray:
    """Give fully transparent pixels their nearest non-transparent RGB colour."""
    opaque = alpha > 0
    if not opaque.any() or opaque.all():
        return rgb
    nearest = distance_transform_edt(~opaque, return_distances=False, return_indices=True)
    result = rgb.copy()
    result[~opaque] = rgb[nearest[0][~opaque], nearest[1][~opaque]]
    return result


def model_scale(model: Any) -> int:
    scale = getattr(model, "scale", None)
    if scale is None:
        scale = getattr(model, "scale", 4)
    if isinstance(scale, (tuple, list)):
        scale = scale[0] if len(scale) == 2 and scale[0] == scale[1] else None
    try:
        scale = int(scale)
    except (TypeError, ValueError):
        scale = 4
    if scale not in (2, 4):
        raise ValueError(f"model scale must be 2 or 4, got {scale}")
    return scale


def run_model(model: Any, rgb: np.ndarray, device: torch.device) -> np.ndarray:
    tensor = torch.from_numpy(np.ascontiguousarray(rgb.transpose(2, 0, 1))).float().div_(255).unsqueeze(0).to(device)
    with torch.inference_mode():
        output = model(tensor)
    if isinstance(output, (tuple, list)):
        output = output[0]
    output = output.clamp(0, 1).squeeze(0).permute(1, 2, 0).cpu().numpy()
    return np.round(output * 255).astype(np.uint8)


def upscale_rgb(rgb: np.ndarray, model: Any, device: torch.device,
                wrap_s: str, wrap_t: str) -> np.ndarray:
    """Pad for each pass, process RGB, and remove model-space borders."""
    scale = model_scale(model)
    passes = 2 if scale == 2 else 1
    result = rgb
    for _ in range(passes):
        padded = pad_image(result, wrap_s, wrap_t)
        result = run_model(model, padded, device)
        border = PAD * scale
        if result.shape[0] < border * 2 or result.shape[1] < border * 2:
            raise ValueError("model output is smaller than its expected padded image")
        result = result[border:-border, border:-border]
    return result


def alpha_upscale(alpha: np.ndarray, size: tuple[int, int], binary: bool) -> np.ndarray:
    image = Image.fromarray(alpha)
    result = np.asarray(image.resize(size, Image.Resampling.BICUBIC)).copy()
    if binary:
        result = np.where(result >= 128, 255, 0).astype(np.uint8)
    return result


def compose_output(rgb: np.ndarray, source_alpha: np.ndarray,
                   alpha_class: str) -> Image.Image:
    if alpha_class == "none":
        return Image.fromarray(rgb)
    alpha = alpha_upscale(source_alpha, (rgb.shape[1], rgb.shape[0]), alpha_class == "binary")
    return Image.fromarray(np.dstack((rgb, alpha)))


def load_spandrel(path: Path, device: torch.device) -> Any:
    try:
        from spandrel import ImageModelDescriptor, ModelLoader
    except ImportError as exc:
        raise RuntimeError("spandrel is not installed; install tools/upscale/requirements.txt") from exc
    descriptor = ModelLoader().load_from_file(str(path))
    if not isinstance(descriptor, ImageModelDescriptor):
        raise ValueError(f"{path} is not a supported spandrel image model")
    descriptor.eval().to(device)
    return descriptor


def load_mapping(path: str | None) -> dict[str, str]:
    if not path:
        return {}
    with open(path, encoding="utf-8") as source:
        mapping = json.load(source)
    if not isinstance(mapping, dict) or any(not isinstance(k, str) or not isinstance(v, str) for k, v in mapping.items()):
        raise ValueError("class mapping must be a JSON object of texture key to class name")
    return mapping


def process(input_dir: Path, output_dir: Path, config_path: Path | None,
            key_classes: dict[str, str], device: torch.device,
            limit: int | None = None) -> tuple[int, list[dict[str, str]], float]:
    with (input_dir / "manifest.json").open(encoding="utf-8") as source:
        manifest = json.load(source)
    rows = manifest.get("textures")
    if not isinstance(rows, list):
        raise ValueError("manifest.json must contain a textures array")
    config = {"models": {"world": "RealESRGAN_x4plus_anime_6B.pth", "ui": "2xHFA2kCompact.safetensors"}}
    if config_path:
        with config_path.open(encoding="utf-8") as source:
            user_config = json.load(source)
        config.update(user_config)
    class_models = config.get("models", {})
    model_dir = Path(config.get("model_dir", Path(__file__).parent / "models"))
    if not model_dir.is_absolute():
        model_dir = (config_path.parent / model_dir) if config_path else (Path(__file__).parent / model_dir)
    selected = rows[:limit] if limit is not None else rows
    model_cache: dict[str, Any] = {}
    out_rows: list[dict[str, Any]] = []
    failures: list[dict[str, str]] = []
    total_start = time.perf_counter()
    output_dir.mkdir(parents=True, exist_ok=True)
    for index, row in enumerate(selected):
        key = str(row.get("key", f"row{index}")) if isinstance(row, dict) else f"row{index}"
        try:
            texture_class = key_classes.get(key, row.get("class", "world"))
            model_name = class_models.get(texture_class)
            if not model_name:
                raise ValueError(f"no model configured for texture class {texture_class!r}")
            model_path = Path(model_name)
            if not model_path.is_absolute():
                model_path = model_dir / model_path
            if model_name not in model_cache:
                if not model_path.is_file():
                    raise FileNotFoundError(f"model weights missing: {model_path}; see tools/upscale/README.md")
                model_cache[model_name] = load_spandrel(model_path, device)
            model = model_cache[model_name]
            source_path = input_dir / row["file"]
            with Image.open(source_path) as im:
                rgba = np.asarray(im.convert("RGBA"), dtype=np.uint8)
            rgb = bleed_transparent(rgba[:, :, :3], rgba[:, :, 3])
            started = time.perf_counter()
            high_rgb = upscale_rgb(rgb, model, device, row.get("wrapS", "clamp"), row.get("wrapT", "clamp"))
            height, width = high_rgb.shape[:2]
            destination = output_dir / row["file"]
            destination.parent.mkdir(parents=True, exist_ok=True)
            compose_output(high_rgb, rgba[:, :, 3], row.get("alpha", "full")).save(destination)
            out_row = dict(row)
            out_row["w"], out_row["h"] = width, height
            out_row["class"] = texture_class
            out_row["model"] = model_name
            out_rows.append(out_row)
            LOG.info("%s: %dx%d -> %dx%d, class=%s model=%s %.3fs", key, rgba.shape[1], rgba.shape[0], width, height,
                     texture_class, model_name, time.perf_counter() - started)
        except Exception as exc:  # noqa: BLE001 - one bad texture must not end the run
            LOG.error("%s -> %s: %s", key, type(exc).__name__, exc)
            failures.append({"key": key, "error": f"{type(exc).__name__}: {exc}"})
    output_manifest = dict(manifest)
    output_manifest["textures"] = out_rows
    with (output_dir / "manifest.json").open("w", encoding="utf-8") as target:
        json.dump(output_manifest, target, indent=2)
        target.write("\n")
    with (output_dir / "failures.json").open("w", encoding="utf-8") as target:
        json.dump(failures, target, indent=2)
        target.write("\n")
    return len(out_rows), failures, time.perf_counter() - total_start


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("input", type=Path, help="bt_texdump export directory")
    parser.add_argument("output", type=Path, help="destination export directory")
    parser.add_argument("--config", type=Path, help="JSON model configuration")
    parser.add_argument("--classes", help="JSON map of texture key to class (for example UI keys)")
    parser.add_argument("--device", default="auto", choices=("auto", "cuda", "mps", "cpu"), help="default: CUDA, then MPS, then CPU")
    parser.add_argument("--limit", type=int, help="process at most this many manifest rows")
    args = parser.parse_args(argv)
    logging.basicConfig(level=logging.INFO, format="%(asctime)s %(levelname)s %(message)s")
    try:
        device = choose_device(args.device)
        LOG.info("device=%s", device)
        count, failures, elapsed = process(args.input, args.output, args.config, load_mapping(args.classes), device,
                                           args.limit)
    except (OSError, ValueError, RuntimeError, KeyError) as exc:
        LOG.error("%s", exc)
        return 1
    LOG.info("wrote %d textures in %.3fs (%.3f s/texture)", count, elapsed, elapsed / count if count else 0.0)
    print(f"ok={count} failures={len(failures)}")
    return 2 if failures else 0


if __name__ == "__main__":
    sys.exit(main())
