/*
Documentation:

Name        : Meenakshi Sujith
Student id  : 26018_105
Batch id    : 26018D
Start Date  : 12-10-2026
End Date    : 22-10-2026
Description : LSB Image Steganography


PROJECT DESCRIPTION:

* The LSB Image Steganography project is a console-based application developed in C programming.
* It hides secret file data inside a BMP image using the Least Significant Bit (LSB) technique.
* The application supports encoding secret files into images and decoding the hidden data to retrieve the original file.
* It uses bitwise operations to embed and extract data, along with file handling to read and write image and secret file contents.
* The project demonstrates the use of structures, functions, pointers, bitwise operators, and binary file operations in C.


FUNCTIONS USED:

check_operation_type() :
→ Identifies whether the user has selected the encoding or decoding operation.

read_and_validate_encode_args() :
→ Validates the source BMP image, secret file extension, and output image filename.

open_files() :
→ Opens the source image, secret file, and destination stego image.

check_capacity() :
→ Checks whether the source image has sufficient capacity to store the secret file data and encoding information.

get_image_size_for_bmp() :
→ Reads the BMP image dimensions and calculates the image data capacity.

get_file_size() :
→ Determines the size of the secret file.

copy_bmp_header() :
→ Copies the BMP header from the source image to the destination image.

encode_magic_string() :
→ Encodes the magic string into the image to identify whether hidden data is present.

encode_secret_file_extn_size() :
→ Encodes the length of the secret file extension into the image.

encode_size_to_lsb() :
→ Encodes an integer into the least significant bits of image bytes.

encode_secret_file_extn() :
→ Encodes the secret file extension into the image.

encode_secret_file_size() :
→ Encodes the size of the secret file into the image.

encode_secret_file_data() :
→ Reads the secret file byte by byte and embeds each byte into the image.

encode_byte_to_lsb() :
→ Embeds one byte of data into the least significant bits of eight image bytes.

encode_data_to_image() :
→ Encodes the given data into the source image and writes the modified image data to the destination.

copy_remaining_img_data() :
→ Copies the remaining image data from the source image to the destination image after encoding.

do_encoding() :
→ Coordinates the complete encoding process, including file opening, capacity checking, encoding, copying, and file closing.

read_and_validate_decode_args() :
→ Validates the input stego image filename and the optional output filename.

do_decoding() :
→ Coordinates the complete decoding process and calls the required decoding functions.

decode_magic_string() :
→ Extracts and verifies the magic string from the stego image.

decode_secret_file_extn_size() :
→ Decodes the size of the hidden secret file extension.

decode_int_from_lsb() :
→ Extracts an integer from the least significant bits of 32 image bytes.

decode_secret_file_extn() :
→ Decodes and retrieves the original secret file extension.

decode_secret_file_size() :
→ Decodes the original secret file size.

decode_byte_from_lsb() :
→ Extracts one byte of data from the least significant bits of eight image bytes.

decode_secret_file_data() :
→ Extracts the hidden file data and writes it to the recovered output file.

close_decode_files() :
→ Closes the files opened during the decoding process.


FILES USED:

test_encode.c :
→ Contains the main function, handles command-line arguments, selects encoding or decoding, and displays operation status.

encode.c :
→ Implements the encoding process, capacity checking, BMP header copying, and embedding of secret data.

encode.h :
→ Defines the EncodeInfo structure, buffer sizes, and encoding function declarations.

decode.c :
→ Implements the decoding process, magic string verification, extraction of file metadata, and recovery of secret data.

decode.h :
→ Defines the DecodeInfo structure, buffer sizes, and decoding function declarations.

common.h :
→ Defines the magic string used to identify hidden data in the image.

types.h :
→ Defines the Status and OperationType enumerations and the uint type.

beautiful.bmp :
→ Acts as the source BMP image used to hide the secret file.

secret.txt :
→ Contains the secret data to be encoded into the image.

stego.bmp :
→ Stores the output BMP image containing the hidden secret data.

recovered.txt :
→ Stores the secret data recovered during decoding.


SAMPLE OUTPUT:

Encoding:

$ ./stego -e beautiful.bmp secret.txt

[INFO] Opening required files
[INFO] Encoding Procedure Started
[INFO] Checking image capacity
[INFO] Sufficient space available
[INFO] Encoding Magic String Signature
[INFO] Encoding Secret File Extension Size
[INFO] Encoding Secret File Extension
[INFO] Encoding Secret File Size
[INFO] Encoding Secret File Data
[INFO] Copying Left Over Data

Encoding completed successfully


Decoding:

$ ./stego -d stego.bmp recovered

[INFO] Decoding Procedure Started
[INFO] Decoding Magic String Signature
[INFO] Decoding Output File Extension Size
[INFO] Decoding Output File Extension
[INFO] Decoding Secret File Size
[INFO] Decoding Secret File Content

Decoding completed successfully

Recovered File Content:

My password is SECRET ;)

*/


#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "decode.h"
#include "types.h"

int main(int argc, char *argv[])
{

    int status;
    status = check_operation_type(argv);
    if (status == e_encode)
    {
        printf("Encode operation is Selected\n");
        if (argc < 4 || argc > 5)
        {
            printf("Usage: ./stego -e <src.bmp> <secret.txt> [output.bmp]\n");
            return 1;
        }
        EncodeInfo encInfo;
        status = read_and_validate_encode_args(argv, &encInfo);

        if (status == e_success)
        {
            printf("Info : Read and Validate is Successfull\n");

            status = do_encoding(&encInfo);

            if (status == e_success)
            {
                printf("Encoding completed successfully\n");
            }
            else
            {
                printf("Encoding failed\n");
            }
        }

        else
        {
            printf("Error : Read and Validate Error\n");
            printf("For Encode -> ./stego.exe -e <src.bmp> <secret.txt> [optional.bmp]\n");
        }
    }

    else if (status == e_decode)
    {
        printf("Decode operation is Selected\n");
        if (argc < 3 || argc > 4)
        {
            printf("Usage: ./stego -d <stego.bmp> [output_filename]\n");
            return 1;
        }

        DecodeInfo decInfo;
        status = read_and_validate_decode_args(argv, &decInfo);

        if (status == e_success)
        {
            printf("Read and Validate is Successful\n");

            status = do_decoding(&decInfo);

            if (status == e_success)
            {
                printf("Decoding completed successfully\n");
            }
            else
            {
                printf("Decoding failed\n");
            }
        }
        else
        {
            printf("Error: Read and Validate failed\n");
            printf("For Decode -> ./stego.exe -d <stego.bmp> [output_filename]\n");
        }
    }
    else
    {
        printf("Invalid Selection\n");
        printf("For Encode -> ./stego.exe -e <src.bmp> <secret.txt> [optional.bmp]\n");
        printf("For Decode -> ./stego.exe -d <stego.bmp> [output_filename]\n");
    }
    return 0;
}
