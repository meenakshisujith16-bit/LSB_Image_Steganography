
#ifndef DECODE_H
#define DECODE_H

#include <stdio.h>
#include "types.h"

/* Buffer sizes used during decoding */
#define MAX_SECRET_BUF_SIZE 1
#define MAX_IMAGE_BUF_SIZE (MAX_SECRET_BUF_SIZE * 8)

/* Maximum size allocated for the secret file extension */
#define MAX_FILE_SUFFIX 4

/*
 * Structure to store all information required for decoding
 * the secret data hidden inside a stego image.
 */
typedef struct _DecodeInfo
{
    char *magic_string;                      // Expected magic string
    char secret_fname[50];                   // Output filename without extension
    FILE *fptr_secret;                       // File pointer for output secret file
    char extn_secret_file[MAX_FILE_SUFFIX +1];  // Decoded secret file extension

    int secret_file_extn_size;               // Size of the secret file extension
    int size_secret_file;                    // Size of the original secret file

    char *stego_image_fname;                 // Input stego image filename
    FILE *fptr_stego_image;                  // File pointer for stego image

} DecodeInfo;

/* Identify the selected operation: encoding or decoding */
OperationType check_operation_type(char *argv[]);

/* Validate command-line arguments and store the filenames */
Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

/* Main function that performs the complete decoding procedure */
Status do_decoding(DecodeInfo *decInfo);

/* Decode and validate the magic string hidden in the image */
Status decode_magic_string(DecodeInfo *decInfo);

/* Decode the size of the hidden secret file extension */
Status decode_secret_file_extn_size(DecodeInfo *decInfo);

/* Reconstruct an integer from the LSBs of 32 image bytes */
Status decode_int_from_lsb(int *size, char *image_buffer);

/* Decode the secret file extension */
Status decode_secret_file_extn(DecodeInfo *decInfo);

/* Decode the size of the original secret file */
Status decode_secret_file_size(DecodeInfo *decInfo);

/* Decode the secret file content and write it to the output file */
Status decode_secret_file_data(DecodeInfo *decInfo);

/* Reconstruct one character from the LSBs of 8 image bytes */
Status decode_byte_from_lsb(char *ch, char *buffer);

/* Close any files opened during decoding */
void close_decode_files(DecodeInfo *decInfo);

#endif
