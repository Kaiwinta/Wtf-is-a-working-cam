# Wtf-is-a-working-cam

This repository main goal is to create a virtual camera where you can apply many effects to use it on teams or discord

Installation

`sudo pacman -S v4l2loopback-dkms linux-headers v4l2loopback-utils v4l-utils opencv`

In order to setup the Virtual Camera you need to run this command

`sudo modprobe v4l2loopback devices=1 video_nr=2 card_label="VirtualCam" exclusive_caps=1`

## Effect configuration

Effects and their key bindings are loaded from `config.json`. Each binding has a
key and an array of effects; each effect has a name and an optional settings
object. An effect's settings can include both its own options and the shared
settings described below. Omitted values retain their defaults.

```json
[
  {
    "key": "E",
    "effects": [
      {
        "name": "ScanlineTear",
        "settings": {
          "bandHeight": 3,
          "runFreq": 50,
          "effectPart": "face"
        }
      }
    ]
  }
]
```

The key must be a single uppercase letter (`A`-`Z`) or digit (`0`-`9`). Pressing
a configured key toggles every effect listed for that binding. Effect names and
setting names are case-sensitive.

### Shared `AEffectConfig` settings

These settings are read by effects derived from `AEffect`:

| Setting | Default | Description |
| --- | --- | --- |
| `runFreq` | `100` | Chance, in percent, of applying the effect on each frame. `0` disables it; `100` runs every frame. |
| `effectWidth` | `-1` | Width of the region in pixels; `-1` uses the full frame width. |
| `effectHeight` | `-1` | Height of the region in pixels; `-1` uses the full frame height. |
| `effectX` | `0` | Left edge of the region, in pixels. |
| `effectY` | `0` | Top edge of the region, in pixels. |
| `effectPart` | `""` | Region selector: `face` applies to the detected face, `!face` to the area outside it, and `background` is reserved but not implemented yet. Other values use the normal frame region. |

`face` and `!face` also accept uppercase spellings (`FACE`, `!FACE`), and
`background` accepts `BACKGROUND`.

### Effects and effect-specific settings

The following options can be placed in an effect's `settings` object. Defaults
shown here apply when the setting is omitted.

| Effect name | Settings and defaults |
| --- | --- |
| `ColorScales` | `red`: `0`, `green`: `0`, `blue`: `0` (channel scales from `0` to `255`); `disco`: `false` (randomize the channel scales each frame when true). |
| `GrayScales` | Color-scales shortcut. Its preset values are documented below. |
| `Disco` | Color-scales shortcut. Its preset values are documented below. |
| `MiddleDuplication` | `red`: `false`, `green`: `false`, `blue`: `false`; set a channel to `true` to mirror that channel across the horizontal center. |
| `Reverse` | `direction`: `""`; use `"horizontal"` or `"vertical"` to select the flip. |
| `Horizontal` | No effect-specific settings; uses only the shared settings. |
| `Vertical` | No effect-specific settings; uses only the shared settings. |
| `FlyEffect` | `frequency`: `1`; controls how often pixels are swapped with random pixels (larger values make swaps less frequent). |
| `SquareSplit` | `width`: `1` number of columns; `height`: `1` number of rows. Values are clamped to at least `1`. |
| `ScanlineTear` | `bandHeight`: `6` rows; `maxOffset`: `48` pixels; `intensity`: `75` percent; `rgbOffset`: `3` pixels of channel separation. `bandHeight` is at least `1`; the other numeric values are clamped to non-negative ranges, with `intensity` limited to `0`-`100`. |
| `Image` | `path`: `""` image path; `x`: `0`, `y`: `0` position in pixels; `frameDelay`: `0` processed frames between GIF frame advances. |
| `Border` | `red`: `0`, `green`: `0`, `blue`: `0` (each `0`-`255`); `thickness`: `5` pixels, clamped to at least `1`. |

For `Reverse`, use a string `direction` setting, for example
`"direction": "vertical"`. Boolean settings such as `"vertical": true` or
`"horizontal": true` are not read by the current parser; the current
`config.json` still contains some of these booleans, so those entries do not
select a flip until changed to `direction`.

### Color-scale shortcuts

`GrayScales` and `Disco` are shortcuts for `ColorScales`. Their preset defaults
are set by `getShortCutSettings` in [Parser.hpp](src/Parser/Parser.hpp):

| Shortcut | `red` | `green` | `blue` | `disco` |
| --- | ---: | ---: | ---: | --- |
| `GrayScales` | `125` | `125` | `125` | `false` |
| `Disco` | `125` | `125` | `125` | `true` |

Settings supplied in `config.json` override these preset values. For example,
this keeps the grayscale shortcut but sets its channels to full strength:

```json
{
  "name": "GrayScales",
  "settings": {
    "red": 255,
    "green": 255,
    "blue": 255
  }
}
```

You can change the shortcut preset defaults themselves in
`getShortCutSettings` in [Parser.hpp](src/Parser/Parser.hpp).

---

**TW Epilespy**

This programm may contain some flashing light effects, use it at your own risks

![Video](Example.gif)

Effects use the full frame by default. Use `effectX`, `effectY`, `effectWidth`,
and `effectHeight` to choose a rectangular region instead.
