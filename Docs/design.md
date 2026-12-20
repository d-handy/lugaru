# Design concept

How every screen of the game should look: the menus, the loading screen,
the text and HUD in game, and the images in the documentation. Only the main
menu and the pause menu follow this concept so far (#28, #34). For the other
screens it describes the target; each screen is changed in its own issue.

Mockups of all screens are in the
[design canvas](https://claude.ai/artifact/UATxpFgHDvUS9BwdcrN2Po).

## Principles

- One left-aligned column from x 144, as in the main menu. On menu screens
  the eye of the background stays visible on the right.
- Serif only for fixed headings and the main actions, drawn as images.
  Everything that changes at run time is Fira Sans.
- Ember marks focus and the one thing to act on. A row never has two accents.
- Everything that matters fits between x 144 and 1296, the 4:3 width.
- In game, text sits on the scene with a dark outline. Only dialogs and the
  console get a panel.

## Colours

The colours are sampled from the menu artwork (`Eyelid.png`, `Lugaru.png`,
the button images).

| Name   | Value     | Use                                                  |
|--------|-----------|------------------------------------------------------|
| Ground | `#040404` | background; panels at 72–85 % opacity                |
| Bone   | `#E8E0D4` | logo, headings, text                                 |
| Ash    | `#8C8880` | section labels, hints, secondary text                |
| Ember  | `#FC683C` | focus, accent bar, values in focus, damage           |
| Rust   | `#C8401C` | destructive actions, blood loss                      |

Two tones between Bone and Ground are used for text only: `#B4ADA2` for
values and body text, `#5A5650` for locked entries.

## Type

Sizes are pixels on the 1920x1080 spec (see [Layout](#layout)).

| Role           | Font                                  | Size | Colour            |
|----------------|---------------------------------------|------|-------------------|
| Heading        | serif caps, image 560x84, no bar      | –    | Bone              |
| Action         | serif caps, image                     | –    | Bone, Rust if destructive |
| Item, text     | Fira Sans SemiBold                    | 32   | Bone              |
| Large value    | Fira Sans SemiBold                    | 40   | Bone              |
| Section label  | Fira Sans SemiBold caps, tracked 0.24 em | 20 | Ash             |
| Hint           | Fira Sans SemiBold                    | 24   | Ash               |
| Console        | monospace (`FontMono.png`)            | 24   | Ash, input Bone   |

Fira Sans is `Textures/FontFiraSans.png`, used by the menus. Text in game
still uses `Textures/Font.png` and moves to Fira Sans with this concept. The
name of the serif in the button images is not documented; the canvas uses
Cinzel in its place.

## Layout

Screens are specified on a 1920x1080 canvas. The menus draw on a grid that
is 480 units high and `480 * width / height` wide; `Menu::fromSpec` and
`Menu::fromSpecTop` convert spec pixels to grid units. Text in game is still
placed on a fixed 1024x768 grid and moves to the spec with this concept.

On a 4:3 screen the grid is 1440 spec pixels wide, so content stays between
x 144 and 1296. The main menu sets the vertical rhythm: logo at y 150,
buttons at y 520, 616 and 712, actions such as Back at y 940.

## Components

| Component     | Normal                                | Focus                                         |
|---------------|---------------------------------------|-----------------------------------------------|
| Action        | serif image, Ember bar 48x2 below     | glow                                          |
| Setting row   | label left, value in `#B4ADA2`        | glow, value in Ember, Ember bar below         |
| List item     | Fira Sans 32                          | glow, Ember bar below                         |
| Item with hint | Fira Sans 40, hint in Ash 24 below   | glow, Ember bar below the hint                |
| Locked item   | `#5A5650`, not clickable              | –                                             |
| Text field    | Bone text on an Ash line, Ember caret | –                                             |
| Cursor        | `Cursor.png`                          | –                                             |
| Map marker    | playable: Ember disc, Bone ring; finished: Ground disc, Bone ring | glow |

The glow is the existing hover effect of the menus (`effectfade`). Headings
have no bar. `Menu::addHeading` and `Menu::addItem` build headings and
items; their positions are the top of the capitals in spec pixels.

On the campaign map the line to a playable level is Ember and the lines
between finished levels are Ground, so only the next goal carries the
accent. The markers are `MapMarker.png` and `MapMarkerDone.png`;
`MapCircle.png` stays as it is for the minimap in game.

## Screens

| Screen          | Code                                   | Concept                                         |
|-----------------|----------------------------------------|-------------------------------------------------|
| Main, pause     | `Menu.cpp`, menus 1 and 2              | built                                           |
| Other menus     | `Menu.cpp`, menus 3–10 and 18          | heading image, sections, rows, Back at y 940    |
| Loading         | `Game::LoadingScreen()`                | `Fire.jpg` at 35 %, LOADING label, no progress bar |
| HUD             | `GameDraw.cpp`                         | damage bar, score and bonus top left            |
| Tutorial        | `Tutorial.cpp`                         | lesson label and text bottom left, hint below   |
| Dialog          | `GameDraw.cpp`, `Dialog`               | panel at the bottom or top, speaker label       |
| Level cleared   | `GameDraw.cpp`                         | heading image, score, time, awards              |
| Console         | `GameDraw.cpp`, devtools               | panel at the top, monospace                     |

Details that differ from the game today:

- Loading: the game counts loading progress by time (`loadtime`), not by
  loaded data, so the screen shows no progress bar.
- HUD: the damage bar is 456x10 at (144, 80), damage in Ember and blood loss
  in Rust on a Bone track at 15 %, instead of green and red.
- Dialog: the scene colour from the dialogue file colours a 4 px bar next to
  the speaker name, not the whole panel. The panel stays Ground at 72 %, so
  the contrast of the text does not depend on the data file.
- Tutorial and bonus text follow the left column instead of the centre.

## Documentation

`Docs/banner_readme_2560x640@2x.png` uses the same system: the serif wordmark
in Bone, HD in Ember on a Rust rule, the tagline as a section label. New
images in the documentation use the same colours and fonts. Screenshots come
from the game at 1920x1080 without added overlays.
