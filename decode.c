#include <stdio.h>
#include <string.h>
#include "decode.h"
#include "types.h"
#include "common.h"

Status do_decoding(DecodeInfo *decInfo)
{
    printf("──────────────────────────────────────────────\n");
    printf("[INFO] Decoding Procedure Started\n");
    printf("──────────────────────────────────────────────\n");
    printf("[INFO] Opening stego image\n");

    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "rb");

    if (decInfo->fptr_stego_image == NULL)
    {
        fprintf(stderr, "ERROR: Failed to open stego image: %s\n",
                decInfo->stego_image_fname);
        perror("fopen");
        return e_failure;
    }

    printf("[INFO] Done\n\n");

    printf("[INFO] Decoding Magic String Signature\n");
    if (decode_magic_string(decInfo) == e_failure)
    {
        printf("Magic string is not present\n");
        close_decode_files(decInfo);
        return e_failure;
    }
    printf("[INFO] Done\n\n");

    printf("[INFO] Decoding Output File Extension Size\n");
    if (decode_secret_file_extn_size(decInfo) == e_failure)
    {
        printf("Error: Failed to get extension size\n");
        close_decode_files(decInfo);
        return e_failure;
    }
    printf("[INFO] Done\n\n");

    printf("[INFO] Decoding Output File Extension\n");
    if (decode_secret_file_extn(decInfo) == e_failure)
    {
        printf("Error: Failed to get extension\n");
        close_decode_files(decInfo);
        return e_failure;
    }
    printf("[INFO] Done\n\n");

    printf("[INFO] Decoding Secret File Size\n");
    if (decode_secret_file_size(decInfo) == e_failure)
    {
        printf("Error: Failed to get file size\n");
        close_decode_files(decInfo);
        return e_failure;
    }
    printf("[INFO] Done\n\n");

    printf("[INFO] Decoding Secret File Content\n");
    if (decode_secret_file_data(decInfo) == e_failure)
    {
        printf("Error: Failed to decode file data\n");
        close_decode_files(decInfo);
        return e_failure;
    }
    printf("[INFO] Done\n\n");

    close_decode_files(decInfo);

    printf("[INFO] Decoding completed successfully\n");
    return e_success;
}

Status read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    decInfo->fptr_stego_image = NULL;
    decInfo->fptr_secret = NULL;

    // Validate input BMP file
    char *bmp = strstr(argv[2], ".bmp");

    if (bmp != NULL && strcmp(bmp, ".bmp") == 0)
    {
        decInfo->stego_image_fname = argv[2];
    }
    else
    {
        printf("Error: Enter a valid BMP file name\n");
        return e_failure;
    }

    // Set default output filename if not provided
    if (argv[3] == NULL)
    {
        printf("[INFO] Output filename not mentioned. Default name: secret_file\n");
        strcpy(decInfo->secret_fname, "secret_file");
    }
    else
    {
        if (strchr(argv[3], '.') != NULL)
        {
            printf("Error: Do not include the file extension in the output filename\n");
            printf("Provide filename without extension, e.g., secret_file\n");
            return e_failure;
        }

        strcpy(decInfo->secret_fname, argv[3]);
    }

    return e_success;
}

Status decode_byte_from_lsb(char *ch, char *buffer)
{
    int i;

    *ch = 0;

    for (i = 0; i < 8; i++)
    {
        *ch = (*ch << 1) | (buffer[i] & 1);
    }

    return e_success;
}

// Decode the magic string to verify data presence
Status decode_magic_string(DecodeInfo *decInfo)
{
    if (fseek(decInfo->fptr_stego_image, 54, SEEK_SET) != 0)
    {
        return e_failure;
    }

    int i;
    char buffer[8], ch, magicString[strlen(MAGIC_STRING) + 1];

    for (i = 0; i < strlen(MAGIC_STRING); i++)
    {
        if (fread(buffer, 8, 1, decInfo->fptr_stego_image) != 1)
        {
            fprintf(stderr, "ERROR: Failed to read from %s while decoding magic string.\n",
                    decInfo->stego_image_fname);
            return e_failure;
        }

        decode_byte_from_lsb(&ch, buffer);
        magicString[i] = ch;
    }

    magicString[i] = '\0';

    // Compare decoded string with MAGIC_STRING constant
    if (strcmp(MAGIC_STRING, magicString) == 0)
    {
        return e_success;
    }

    return e_failure;
}

/* Decode the size of the secret file extension */
Status decode_secret_file_extn_size(DecodeInfo *decInfo)
{
    char buffer[32];

    if (fread(buffer, 32, 1, decInfo->fptr_stego_image) != 1)
    {
        fprintf(stderr, "ERROR: Failed to read secret file extension size.\n");
        return e_failure;
    }

    decode_int_from_lsb(&decInfo->secret_file_extn_size, buffer);

    if (decInfo->secret_file_extn_size <= 0 ||
        decInfo->secret_file_extn_size >= sizeof(decInfo->extn_secret_file))
    {
        fprintf(stderr, "ERROR: Invalid secret file extension size.\n");
        return e_failure;
    }

    return e_success;
}

// Decode an integer from LSBs of image bytes
Status decode_int_from_lsb(int *size, char *image_buffer)
{
    int i;

    *size = 0;

    for (i = 0; i < 32; i++)
    {
        *size = (*size << 1) | (image_buffer[i] & 1);
    }

    return e_success;
}

// Decode the secret file extension
Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    char buffer[8];
    char ch;
    int i;

    for (i = 0; i < decInfo->secret_file_extn_size; i++)
    {
        if (fread(buffer, 8, 1, decInfo->fptr_stego_image) != 1)
        {
            fprintf(stderr, "ERROR: Failed to read secret file extension.\n");
            return e_failure;
        }

        decode_byte_from_lsb(&ch, buffer);
        decInfo->extn_secret_file[i] = ch;
    }

    decInfo->extn_secret_file[i] = '\0';

    return e_success;
}

// Decode the size of the secret file
Status decode_secret_file_size(DecodeInfo *decInfo)
{
    char buffer[32];

    if (fread(buffer, 32, 1, decInfo->fptr_stego_image) != 1)
    {
        fprintf(stderr, "ERROR: Failed to read secret file size.\n");
        return e_failure;
    }

    decode_int_from_lsb(&decInfo->size_secret_file, buffer);

    return e_success;
}

// Decode the secret file data
Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char buffer[8];
    char ch;
    int i;

    char output_fname[100];

    strcpy(output_fname, decInfo->secret_fname);
    strcat(output_fname, decInfo->extn_secret_file);

    decInfo->fptr_secret = fopen(output_fname, "w");

    if (decInfo->fptr_secret == NULL)
    {
        fprintf(stderr, "ERROR: Unable to create output file.\n");
        return e_failure;
    }

    for (i = 0; i < decInfo->size_secret_file; i++)
    {
        if (fread(buffer, 8, 1, decInfo->fptr_stego_image) != 1)
        {
            fprintf(stderr, "ERROR: Failed to read secret file data.\n");
            fclose(decInfo->fptr_secret);
            decInfo->fptr_secret = NULL;
            return e_failure;
        }

        decode_byte_from_lsb(&ch, buffer);

        if (fwrite(&ch, 1, 1, decInfo->fptr_secret) != 1)
        {
            fprintf(stderr, "ERROR: Failed to write secret file data.\n");
            fclose(decInfo->fptr_secret);
            decInfo->fptr_secret = NULL;
            return e_failure;
        }
    }

    fclose(decInfo->fptr_secret);
    decInfo->fptr_secret = NULL;

    return e_success;
}

// Close all files used for decoding
void close_decode_files(DecodeInfo *decInfo)
{
    if (decInfo->fptr_stego_image != NULL)
    {
        fclose(decInfo->fptr_stego_image);
        decInfo->fptr_stego_image = NULL;
    }

    if (decInfo->fptr_secret != NULL)
    {
        fclose(decInfo->fptr_secret);
        decInfo->fptr_secret = NULL;
    }
}