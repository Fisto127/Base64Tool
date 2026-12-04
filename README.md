# Base64 Tool

A lightweight command-line tool written in **C** for encoding and decoding data using Base64.
The tool supports both text input and file operations, allowing you to encode files into Base64 and reconstruct them back into their original binary form.
This project was built as a practical exercise to strengthen my understanding of C programming, particularly memory management, pointers, dynamic allocation, file handling, and binary data processing.

## Features

- Encode and decode text.
- Encode files into Base64.
- Decode Base64 files back into their original format.
- Automatically detect common file types using file signatures (magic bytes).
- Request a file extension manually when the format cannot be identified.
- Handle binary files, including images, documents, audio and video.

## How It Works

The project implements Base64 encoding and decoding directly in C, without relying on external Base64 libraries.
For file operations, data is read in binary mode to preserve its original contents. During decoding, the tool attempts to identify the original file format by checking its signature bytes. If no supported signature is found, the user can specify the extension manually.

## Technologies

- C
- Standard C Library
- GCC

## Building

Compile the project using GCC:

```bash
gcc -Wall -Wextra -Wpedantic -std=c99 -Iinclude src/main.c src/base64.c src/input.c src/file.c src/extensions.c -o base64
```

Run:

```bash
./base64
```

## Limitations

No streaming support: Files are currently read into memory before encoding or decoding. Make sure sufficient memory is available for the input and output buffers, especially when working with large files.

File type detection is limited to the signatures currently supported by the tool. Unknown formats require manual extension input.