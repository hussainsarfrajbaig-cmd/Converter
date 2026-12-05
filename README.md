# RadialConvert

**Drag a file, hold Shift, drop it on a format. Done.**

RadialConvert is a local-first file conversion and editing tool for the GNOME desktop on Linux. Hold **Shift** while dragging a file out of your file manager, and a radial menu appears around the cursor showing every format the file can be converted to. Drop the file on a wedge and the converted copy is saved next to the original. No apps to open, no uploads, no waiting.

> **Status:** Early development. The feature set below describes the project goals; see the [Roadmap](#roadmap) for what is implemented.

---

## Table of Contents

- [Features](#features)
- [How It Works](#how-it-works)
- [Supported Formats](#supported-formats)
- [Architecture](#architecture)
- [Requirements](#requirements)
- [Installation](#installation)
- [Usage](#usage)
- [Roadmap](#roadmap)
- [Privacy](#privacy)
- [Contributing](#contributing)
- [License](#license)

---

## Features

- **Radial drop menu:** hold Shift while dragging a file to open a circular menu at the cursor with all compatible output formats.
- **Instant conversion:** drop the file on a format and the result is saved in the same folder.
- **Editing mode:** hold Option + Shift to switch the menu to editing tools:
  - Crop
  - Compress
  - Trim video
  - Annotate images
  - Remove metadata
  - Add background (padding and gradient)
- **Batch processing:** drop multiple files at once and convert them in one step.
- **Broad format coverage:** target of 275+ conversions across images, video, audio, PDFs, and documents.
- **100% local:** every operation runs on your machine. Files are never uploaded anywhere.

## How It Works

1. Start dragging a file from your file manager.
2. Hold **Shift**. The radial menu appears around the cursor, showing only the formats compatible with that file type.
3. Drop the file on the desired wedge (for example, **JPG**).
4. The converted file appears in the same folder as the original.

Hold **Option + Shift** instead to open the editing tools menu.

## Supported Formats

Conversions are provided by established open-source tools, selected per file type.

| Category  | Engine                         | Examples                           |
| --------- | ------------------------------ | ---------------------------------- |
| Images    | ImageMagick / libvips          | PNG, JPG, WebP, TIFF, GIF, BMP     |
| PDF       | poppler (`pdftoppm`)           | PDF to JPG / PNG                   |
| Video     | FFmpeg                         | MP4, MKV, WebM, GIF                |
| Audio     | FFmpeg                         | MP3, WAV, FLAC, OGG, AAC           |
| Documents | Pandoc, LibreOffice (headless) | DOCX, PDF, HTML, Markdown, ODT     |
| Metadata  | ExifTool                       | Strip EXIF and other metadata      |

The exact list of available output formats is generated from the installed tools.

## Architecture

RadialConvert is split into two independent components:

```
┌──────────────────────────────┐        ┌───────────────────────────────┐
│  GNOME Shell extension (JS)  │        │  Conversion engine (CLI)      │
│  - global modifier tracking  │  call  │  - file type -> format map    │
│  - radial menu overlay       ├───────►│  - wraps FFmpeg, ImageMagick, │
│  - drag-and-drop targets     │        │    poppler, Pandoc, ExifTool  │
└──────────────────────────────┘        │  - writes output beside input │
                                        └───────────────────────────────┘
```

- **Conversion engine:** a standalone command-line tool that detects the input type, lists compatible outputs, and performs the conversion. It can be used and tested without the desktop integration.
- **GNOME Shell extension:** draws the radial menu, listens for Shift / Option + Shift, receives dropped files, and invokes the engine.

Crop and background tools additionally use a small GTK4 editor window.

## Requirements

- Linux with **GNOME Shell** (Wayland or X11)
- Python 3.10+
- Command-line tools, as needed for the formats you use:
  - `ffmpeg`
  - `imagemagick` or `libvips`
  - `poppler-utils`
  - `pandoc`
  - `libreoffice`
  - `exiftool`

On Debian/Ubuntu:

```bash
sudo apt install ffmpeg imagemagick poppler-utils pandoc libreoffice libimage-exiftool-perl
```

## Installation

> Installation steps will be finalized once the first release is available.

```bash
# 1. Clone the repository
git clone <repository-url>
cd radialconvert

# 2. Install the conversion engine
pip install --user .

# 3. Install and enable the GNOME Shell extension
# (instructions to be added)
```

## Usage

**Convert a file**

1. Drag a file in your file manager.
2. Hold `Shift`.
3. Drop it on the target format in the radial menu.

**Edit a file**

1. Drag a file in your file manager.
2. Hold `Option + Shift` (the key mapped to Option on your keyboard, typically `Alt`).
3. Drop it on the tool you want.

**Use the engine directly (planned)**

```bash
radialconvert convert input.pdf --to jpg
radialconvert formats input.pdf
```

## Roadmap

- [ ] Conversion engine with file type and format mapping
- [ ] PDF to JPG proof of concept
- [ ] Drag-and-drop prototype in a GNOME Shell extension
- [ ] Radial menu overlay at the cursor
- [ ] Image, audio, and video conversions
- [ ] Document conversions
- [ ] Editing mode: compress, strip metadata, trim
- [ ] Editor window: crop, annotate, add background
- [ ] Batch processing
- [ ] Packaging and installation guide

## Privacy

All processing happens on your device. RadialConvert makes no network requests and uploads nothing, so private documents and photos never leave your machine.

## Contributing

Contributions are welcome once the core is in place. Please open an issue to discuss significant changes before submitting a pull request.

## License

License to be determined.
