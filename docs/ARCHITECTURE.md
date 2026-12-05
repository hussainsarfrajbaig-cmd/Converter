
# QuickConvert Architecture

## 1. Overview

QuickConvert follows a modular desktop application architecture.

The application is divided into independent components
to make development, testing, and future platform support easier.

## 2. Core Modules

### User Interface

Responsible for:
- Main application window
- Radial menu rendering
- User interactions
- Keyboard modifier states
- Drag-and-drop interface

### File Detection

Responsible for:
- File extension detection
- MIME type identification
- File validation
- Supported format identification

### Format Registry

Responsible for:
- Available input formats
- Available output formats
- Format compatibility
- Conversion capability lookup

### Conversion Engine

Responsible for:
- Conversion requests
- Conversion execution
- Error handling
- Output management

### Editing Engine

Responsible for:
- Image cropping
- Image compression
- Annotation
- Background editing
- Video trimming

### Platform Integration

Responsible for:
- Operating-system-specific APIs
- Global drag monitoring
- Keyboard modifiers
- Desktop integration

## 3. Design Principles

1. Local-first processing.
2. Modular architecture.
3. Separation of UI and processing logic.
4. Cross-platform compatibility.
5. Safe file handling.
6. Extensible conversion system.

## 4. Processing Flow

File Selection
    -> File Detection
    -> Format Registry
    -> User Operation
    -> Conversion Engine
    -> Output Validation
    -> Save Result

## 5. Platform Strategy

The core conversion engine should remain platform-independent.

Platform-specific functionality will be isolated inside
the platform module.

Initial target: Linux.

Future targets: Windows and macOS.
