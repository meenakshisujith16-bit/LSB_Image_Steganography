# LSB Image Steganography

A command-line **LSB Image Steganography application developed using C programming** that allows users to hide secret file data inside BMP images and retrieve the hidden information through encoding and decoding operations.

This project focuses on implementing the Least Significant Bit (LSB) technique using bitwise operations, binary file handling, structures, pointers, and modular programming in C.

## Features

- **Encode Secret Data:** Hide secret file contents inside a BMP image using the LSB technique.
- **Decode Secret Data:** Extract the hidden information from a stego image and reconstruct the original secret file.
- **Magic String Verification:** Use a predefined magic string to identify whether the image contains hidden data.
- **File Extension Encoding:** Store and retrieve the original secret file extension.
- **File Size Encoding:** Embed and extract the original secret file size.
- **Capacity Checking:** Verify whether the source BMP image has sufficient capacity to store the secret data.
- **BMP Header Preservation:** Preserve the original BMP header while generating the stego image.
- **File Handling:** Read and write image and secret file data using binary file operations.

## Technologies Used

- C Programming
- GCC Compiler
- Visual Studio Code
- Standard C Libraries
- Bitwise Operations
- Binary File Handling
- BMP Image Processing

## Project Structure

```text
LSB-Image-Steganography/
│
├── test_encode.c
├── encode.c
├── encode.h
├── decode.c
├── decode.h
├── common.h
├── types.h
├── beautiful.bmp
├── secret.txt
├── stego.bmp
└── README.md
```

## Getting Started

### Prerequisites

- GCC compiler
- Visual Studio Code or any C development environment
- Basic understanding of C programming and bitwise operations

### Clone the Repository

```bash
git clone https://github.com/meenakshisujith16-bit/LSB_Image_Steganography.git
```

Navigate to the project directory:

```bash
cd LSB_Image_Steganography
```

### Compile the Project

```bash
gcc test_encode.c encode.c decode.c -o stego
```

### Run the Application

**Encoding:**

```bash
./stego -e beautiful.bmp secret.txt
```

**Decoding:**

```bash
./stego -d stego.bmp recovered
```

The decoded file will be generated using
