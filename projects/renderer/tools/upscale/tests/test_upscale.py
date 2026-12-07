import numpy as np
import torch

from tools.upscale.upscale import alpha_upscale, choose_device, compose_output, upscale_rgb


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
