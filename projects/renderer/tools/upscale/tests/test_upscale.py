import json
from pathlib import Path

import numpy as np
import torch
from PIL import Image

from tools.upscale.upscale import alpha_upscale, choose_device, compose_output, main as upscale_main, upscale_rgb


class NearestModel:
    """Deterministic 4x fake model used without model weights."""
    scale = 4

    def __call__(self, image):
        return torch.nn.functional.interpolate(image, scale_factor=4, mode="nearest")


def test_wrap_padding_preserves_both_tiling_seams():
    texture = np.zeros((5, 7, 3), dtype=np.uint8)
    texture[:, 0] = texture[:, -1] = (20, 40, 60)
    texture[0, :] = texture[-1, :] = (20, 40, 60)
    output = upscale_rgb(texture, NearestModel(), torch.device("cpu"), "wrap", "wrap")
    assert output.shape == (20, 28, 3)
    assert np.array_equal(output[:, 0], output[:, -1])
    assert np.array_equal(output[0, :], output[-1, :])


def test_binary_alpha_stays_binary_after_bicubic_scaling():
    alpha = np.array([[0, 255], [255, 0]], dtype=np.uint8)
    result = alpha_upscale(alpha, (8, 8), binary=True)
    assert set(np.unique(result)) <= {0, 255}


def test_clamp_padding_does_not_wrap():
    from tools.upscale.upscale import pad_image

    image = np.zeros((2, 3, 3), dtype=np.uint8)
    image[:, 0] = 10
    image[:, -1] = 200
    padded = pad_image(image, "clamp", "clamp", amount=1)
    assert np.array_equal(padded[1, 0], image[0, 0])
    assert np.array_equal(padded[1, -1], image[0, -1])
    assert np.array_equal(padded[0], padded[1])
    assert not np.array_equal(padded[1, 0], image[0, -1])


def test_alpha_none_is_fully_opaque_or_absent_in_output():
    rgb = np.full((4, 8, 3), 127, dtype=np.uint8)
    alpha = np.zeros((1, 2), dtype=np.uint8)
    result = compose_output(rgb, alpha, "none")
    assert result.mode == "RGB"
    assert result.size == (8, 4)
    assert choose_device("cpu").type == "cpu"


def _write_export(export: Path, corrupt_key: str | None = None) -> None:
    """Write a 3-row synthetic export, making one PNG unreadable when corrupt_key is set."""
    (export / "tex").mkdir(parents=True, exist_ok=True)
    rows = []
    for key in ("good1", "good2", "bad"):
        relative = f"tex/{key}.png"
        path = export / relative
        if key == corrupt_key:
            path.write_bytes(b"this is not a png")
        else:
            Image.fromarray(np.full((4, 6, 3), 40, dtype=np.uint8)).save(path)
        rows.append({"key": key, "file": relative, "class": "world",
                     "wrapS": "wrap", "wrapT": "wrap", "alpha": "full"})
    manifest = {"textures": rows}
    (export / "manifest.json").write_text(json.dumps(manifest), encoding="utf-8")


def _run_export(monkeypatch, tmp_path: Path, corrupt_key: str | None = None) -> int:
    export = tmp_path / "in"
    output = tmp_path / "out"
    _write_export(export, corrupt_key)
    config = tmp_path / "config.json"
    config.write_text(json.dumps({"model_dir": ".", "models": {"world": "fake.pth"}}), encoding="utf-8")
    (tmp_path / "fake.pth").write_bytes(b"stub")
    monkeypatch.setattr("tools.upscale.upscale.load_spandrel", lambda path, device: NearestModel())
    code = upscale_main([str(export), str(output), "--config", str(config), "--device", "cpu"])
    return code


def test_corrupt_png_is_skipped_and_reported(monkeypatch, tmp_path):
    code = _run_export(monkeypatch, tmp_path, corrupt_key="bad")
    output = tmp_path / "out"
    written = json.loads((output / "manifest.json").read_text(encoding="utf-8"))["textures"]
    assert [row["key"] for row in written] == ["good1", "good2"]
    assert (output / "tex" / "good1.png").is_file()
    assert (output / "tex" / "good2.png").is_file()
    assert not (output / "tex" / "bad.png").exists()
    failures = json.loads((output / "failures.json").read_text(encoding="utf-8"))
    assert len(failures) == 1
    assert failures[0]["key"] == "bad"
    assert failures[0]["error"].startswith("UnidentifiedImageError")
    assert code == 2


def test_clean_export_reports_no_failures(monkeypatch, tmp_path):
    code = _run_export(monkeypatch, tmp_path)
    failures = json.loads((tmp_path / "out" / "failures.json").read_text(encoding="utf-8"))
    assert failures == []
    assert code == 0
