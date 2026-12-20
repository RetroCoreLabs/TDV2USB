# Contributing to TDV2USB

## Getting a build

| # | Requirement | Needed for | How to check |
|---|---|---|---|
| 1 | arduino-cli with the ESP32 core 3.3.12 | the firmware | `arduino-cli core list` |
| 2 | CMake 3.16 or newer and a C11 compiler | the key map test | `cmake --version` |
| 3 | Python 3 | the document check and the documentation site | `python --version` |

The commands are in [docs/FIRMWARE.md](../docs/FIRMWARE.md#build-and-test).

## Documentation site

<https://retrocorelabs.github.io/TDV2USB/> is built from the Markdown files of this repository by
MkDocs with the Material theme, on every push to `master` (`.github/workflows/docs.yml`). The page
tree on the left is made from the folders: a new `.md` file is on the site without further work.
What is left out, and the addresses of the earlier site that are forwarded, are in
`docs-site/mkdocs.yml`; links to files that are not on the site are sent to GitHub by
`docs-site/hooks.py`.

Build it before pushing a change to a document, from the repository root, into a folder outside the
checkout. It must end without a warning:

```
python -m venv ../tdv2usb-site-venv
../tdv2usb-site-venv/bin/pip install -r docs-site/requirements.txt
../tdv2usb-site-venv/bin/mkdocs build --strict -f docs-site/mkdocs.yml -d ../tdv2usb-site-out
```

On Windows the two programs are in `..\tdv2usb-site-venv\Scripts\`.

## What the code is expected to look like

 - C11. Keyboard logic goes in the C files; `TDV2USB.ino` only joins them to the Arduino USB classes.
 - Four spaces, braces on their own line, 100 columns, plain ASCII.
 - Functions are named `module_verb` and documented in the header.
 - No warnings with the flags in `src/tests/CMakeLists.txt`.
 - A new or changed key code gets a check in `src/tests/test_keymap.c`.
 - Keep the comments that name a source: a ROM address, a manual page, a measurement.

## Facts about the hardware

Say where each one comes from: measured on which keyboard, read in which document. If it is a
guess, write that it is. A wrong pin can destroy a keyboard that cannot be replaced.

## Submitting a change

 1. Branch off `master`.
 2. One change per commit. Say what changed and why, in plain words.
 3. Run the test, build for both modules, and run `python src/tools/check-docs.py`. After a change
    to a document, build the documentation site as above.
 4. Say in the pull request what you checked and how: "Ctrl+F2 read from a 965313-1 keyboard, test
    added" rather than "works".

By contributing you agree that your work is under the MIT licence in [LICENSE](../LICENSE).
