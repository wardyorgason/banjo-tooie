# Texture upscaler

`upscale.py` reads a `bt_texdump` export (`manifest.json` and `tex/*.png`). It writes a 4x PNG pack with the same relative filenames. The output manifest keeps each row and records its new dimensions, class, and model. Treat input exports and output packs as runtime data. Do not commit them.

## Environment and model weights

Create a virtual environment and install the pinned dependencies from the repository root:

```sh
python -m venv .venv-upscale
. .venv-upscale/bin/activate       # Windows PowerShell: .venv-upscale\Scripts\Activate.ps1
python -m pip install -r tools/upscale/requirements.txt
```

Use Python 3.9–3.13. PyTorch 2.7.1 has no Python 3.14 wheels. Select a matching CUDA or CPU wheel at [PyTorch's install selector](https://pytorch.org/get-started/locally/). The macOS wheel supports MPS on compatible hardware. To fetch the weights into the ignored model directory:

```sh
python -c "from huggingface_hub import hf_hub_download; from pathlib import Path; d=Path('tools/upscale/models'); d.mkdir(exist_ok=True); hf_hub_download('ximso/RealESRGAN_x4plus_anime_6B', 'RealESRGAN_x4plus_anime_6B.pth', local_dir=d); hf_hub_download('Phips/2xHFA2kCompact', '2xHFA2kCompact.safetensors', local_dir=d)"
```

The UI model, `RealESRGAN_x4plus.pth`, comes from the Real-ESRGAN v0.1.0 release. Download it into the same folder:

```sh
curl -L -o tools/upscale/models/RealESRGAN_x4plus.pth https://github.com/xinntao/Real-ESRGAN/releases/download/v0.1.0/RealESRGAN_x4plus.pth
```

Git does not store model weights. `spandrel` reads the `.pth` and `.safetensors` weights and places models on the selected device.

## Run

```sh
python tools/upscale/upscale.py /path/to/texdump /path/to/upscaled --config tools/upscale/config.json
```

The script selects CUDA, then Apple MPS, then CPU. It logs the selected device. Set `--device cuda`, `--device mps`, or `--device cpu` to choose a device. The config assigns a model to each texture class (`world` and `ui`). 

By default, world textures use `RealESRGAN_x4plus_anime_6B`. UI textures (HUD sprites and font glyphs) use `RealESRGAN_x4plus`. Ward chose it on 2026-12-07 from a comparison of six methods (DEC-89).

Use `--classes path/to/key-classes.json` to assign keys to classes, for example `{"0123456789abcdef":"ui"}`. The script assigns `world` to keys without a class override. Use `--limit 50` to run a smoke test on at most 50 textures.

A failed texture no longer stops the run: the script logs `key -> ErrorType: message` and continues to the next one. The output manifest omits the bad row, and `failures.json` in the output folder lists `{key, error}` for each. The script prints `ok=N failures=M` and exits 0 when nothing failed, or 2 when anything did.

The script processes each texture in these steps:

1. Bleed the nearest opaque RGB color into transparent texels.
2. Pad each edge by 96 source pixels to cover the 92-pixel RealESRGAN receptive radius (23 blocks × 4 convolutions × 2 pixels). This padding also gives HFA ample context.
3. Pad each S and T axis by its manifest mode: wrap, symmetric mirror, or edge clamp.
4. For 4x output, run RGB through `2xHFA2kCompact` twice with padding before each pass.
5. Resize alpha separately with bicubic interpolation. Set `alpha=binary` to 0 or 255 at the 50% threshold. Write RGB without alpha for `alpha=none`.

## Tests

The CPU-only tests use a tiny deterministic fake model and need no weight downloads:

```sh
python -m pytest tools/upscale/tests -q
```

They cover tiling seams, binary alpha, clamp padding, and opaque/absent output for `alpha=none`.
