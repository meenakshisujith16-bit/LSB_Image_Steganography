#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "types.h"
#include "common.h"

Status do_encoding(EncodeInfo *encInfo)
{
    printf("[INFO] Opening requried files\n");

    if (open_files(encInfo) == e_failure)
    {
        printf("ERROR: Error opening files\n");
        return e_failure;
    }

    printf("[INFO]   Done\n\n");
    printf("----------------------------------------------\n");
    printf("[INFO]   Encoding Procedure Started \n");
    printf("----------------------------------------------\n");

    // Capacity check
    printf("[INFO] Checking for %s capacity to handle %s\n",
           encInfo->src_image_fname, encInfo->secret_fname);

    if (check_capacity(encInfo) == e_failure)
    {
        printf("ERROR:  Insufficient image capacity for encoding\n");
        goto failure;
    }

    printf("[INFO] Sufficient space available\n");
    printf("[INFO] Done. Found OK\n\n");

    // Copy BMP header
    printf("[INFO] Copying Image Header\n");

    if (copy_bmp_header(encInfo->fptr_src_image,
                        encInfo->fptr_stego_image) == e_failure)
    {
        printf("ERROR:  Failed to copy BMP header\n");
        goto failure;
    }

    printf("[INFO]  Done\n\n");

    // Encode magic string
    printf("[INFO] Encoding Magic String Signature\n");

    if (encode_magic_string(MAGIC_STRING, encInfo) == e_failure)
    {
        printf("ERROR:  Failed to encode magic string\n");
        goto failure;
    }

    printf("[INFO]  Done\n\n");

    // Encode secret file extension size
    printf("[INFO] Encoding %s File Extension Size\n",
           encInfo->secret_fname);

    if (encode_secret_file_extn_size(
            strlen(encInfo->extn_secret_file), encInfo) == e_failure)
    {
        printf("ERROR:  Failed to encode file extension size\n");
        goto failure;
    }

    printf("[INFO]  Done\n\n");

    // Encode secret file extension
    printf("[INFO] Encoding %s File Extension \n",
           encInfo->secret_fname);

    if (encode_secret_file_extn(encInfo->extn_secret_file,
                                encInfo) == e_failure)
    {
        printf("ERROR:  Failed to encode file extension\n");
        goto failure;
    }

    printf("[INFO]  Done\n\n");

    // Encode secret file size
    printf("[INFO] Encoding %s File Size\n", encInfo->secret_fname);

    if (encode_secret_file_size(encInfo->size_secret_file,
                                encInfo) == e_failure)
    {
        printf("ERROR:  Failed to encode secret file size\n");
        goto failure;
    }

    printf("[INFO]  Done\n\n");

    // Encode actual file data
    printf("[INFO] Encoding %s File Data\n", encInfo->secret_fname);

    if (encode_secret_file_data(encInfo) == e_failure)
    {
        fprintf(stderr, "ERROR:  Failed to encode secret file data\n");
        goto failure;
    }

    printf("[INFO]  Done\n\n");

    // Copy remaining image data
    printf("[INFO] Copying Left Over Data\n");

    if (copy_remaining_img_data(encInfo->fptr_src_image,
                                encInfo->fptr_stego_image) == e_failure)
    {
        printf("ERROR:  Failed to copy remaining image data\n");
        goto failure;
    }

    printf("[INFO]  Done\n\n");

    // Close files after successful encoding
    fclose(encInfo->fptr_src_image);
    fclose(encInfo->fptr_secret);
    fclose(encInfo->fptr_stego_image);

    encInfo->fptr_src_image = NULL;
    encInfo->fptr_secret = NULL;
    encInfo->fptr_stego_image = NULL;

    return e_success;

failure:
    if (encInfo->fptr_src_image != NULL)
    {
        fclose(encInfo->fptr_src_image);
        encInfo->fptr_src_image = NULL;
    }

    if (encInfo->fptr_secret != NULL)
    {
        fclose(encInfo->fptr_secret);
        encInfo->fptr_secret = NULL;
    }

    if (encInfo->fptr_stego_image != NULL)
    {
        fclose(encInfo->fptr_stego_image);
        encInfo->fptr_stego_image = NULL;
    }

    return e_failure;
}

OperationType check_operation_type(char *argv[])
{
    if (argv[1] == NULL)
    {
        return e_unsupported;
    }
    if (strcmp(argv[1], "-e") == 0)
    {
        return e_encode;
    }
    else if (strcmp(argv[1], "-d") == 0)
    {
        return e_decode;
    }
    else
    {
        return e_unsupported;
    }
}

Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    encInfo->fptr_src_image = NULL;
    encInfo->fptr_stego_image = NULL;
    encInfo->fptr_secret = NULL;

    // Check source image file extension
    char *bmp = strstr(argv[2], ".bmp");

    if ((bmp != NULL) && (strcmp(bmp, ".bmp") == 0))
    {
        encInfo->src_image_fname = argv[2];
    }
    else
    {
        printf("ERROR: Invalid source image name\n");
        printf("[INFO] Source image must have a .bmp extension\n");
        return e_failure;
    }

    // Check secret file extension
    char *sh = strstr(argv[3], ".sh");
    char *txt = strstr(argv[3], ".txt");
    char *c = strstr(argv[3], ".c");

    if ((c != NULL) && (strcmp(c, ".c") == 0))
    {
        encInfo->secret_fname = argv[3];
        strcpy(encInfo->extn_secret_file, ".c");
    }
    else if ((txt != NULL) && (strcmp(txt, ".txt") == 0))
    {
        encInfo->secret_fname = argv[3];
        strcpy(encInfo->extn_secret_file, ".txt");
    }
    else if ((sh != NULL) && (strcmp(sh, ".sh") == 0))
    {
        encInfo->secret_fname = argv[3];
        strcpy(encInfo->extn_secret_file, ".sh");
    }
    else
    {
        printf("ERROR: Unsupported secret file extension\n");
        printf("[INFO] Secret file must have .c, .txt, or .sh extension\n");
        return e_failure;
    }

    if (argv[4] == NULL)
    {
        printf("[INFO] Output image name not provided. Creating default file name as 'stego.bmp'\n");
        encInfo->stego_image_fname = "stego.bmp";
    }
    else
    {
        char *bmp2 = strstr(argv[4], ".bmp");

        if ((bmp2 != NULL) && (strcmp(bmp2, ".bmp") == 0))
        {
            encInfo->stego_image_fname = argv[4];
        }
        else
        {
            printf("ERROR: %s must have the .bmp extension\n", argv[4]);
            return e_failure;
        }
    }

    return e_success;
}

/* Function Definitions */

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */

uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    unsigned short type;

    // Check BMP signature
    rewind(fptr_image);

    if (fread(&type, sizeof(type), 1, fptr_image) != 1)
    {
        printf("ERROR: Unable to read BMP signature\n");
        return 0;
    }

    if (type != 0x4D42)
    {
        printf("ERROR: Invalid BMP file\n");
        return 0;
    }

    // Seek to 18th byte
    if (fseek(fptr_image, 18, SEEK_SET) != 0)
    {
        return 0;
    }

    // Read the width
    if (fread(&width, sizeof(int), 1, fptr_image) != 1)
    {
        return 0;
    }
    printf("width = %u\n", width);

    // Read the height
    if (fread(&height, sizeof(int), 1, fptr_image) != 1)
    {
        return 0;
    }
    printf("height = %u\n", height);

    // Return image capacity
    return width * height * 3;
}

/*
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */

Status open_files(EncodeInfo *encInfo)
{
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "rb");
    if (encInfo->fptr_src_image == NULL)
    {
        return e_failure;
    }

    encInfo->fptr_secret = fopen(encInfo->secret_fname, "rb");
    if (encInfo->fptr_secret == NULL)
    {
        fclose(encInfo->fptr_src_image);
        encInfo->fptr_src_image = NULL;
        return e_failure;
    }

    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "wb");
    if (encInfo->fptr_stego_image == NULL)
    {
        fclose(encInfo->fptr_src_image);
        fclose(encInfo->fptr_secret);

        encInfo->fptr_src_image = NULL;
        encInfo->fptr_secret = NULL;

        return e_failure;
    }

    return e_success;
}

// Check if the image has enough capacity
Status check_capacity(EncodeInfo *encInfo)
{
    encInfo->image_capacity =
        get_image_size_for_bmp(encInfo->fptr_src_image);

    if (encInfo->image_capacity == 0)
    {
        printf("ERROR: Invalid image dimensions\n");
        return e_failure;
    }

    encInfo->size_secret_file =
        get_file_size(encInfo->fptr_secret);

    int encode_size = (strlen(MAGIC_STRING) + 4 +
                       strlen(encInfo->extn_secret_file) + 4 +
                       encInfo->size_secret_file) *
                      8;

    if (encInfo->image_capacity >= encode_size)
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}

// Get the size of a file
uint get_file_size(FILE *fptr)
{
    fseek(fptr, 0, SEEK_END);
    uint size = ftell(fptr);
    rewind(fptr);
    return size;
}

Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    char cptr[54];

    rewind(fptr_src_image);

    if (fread(cptr, 1, 54, fptr_src_image) != 54)
    {
        fprintf(stderr, "ERROR: Unable to read BMP header from the source file.\n");
        return e_failure;
    }

    if (fwrite(cptr, 1, 54, fptr_dest_image) != 54)
    {
        fprintf(stderr, "ERROR: Unable to write BMP header to the destination file.\n");
        return e_failure;
    }

    return e_success;
}

Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    if (magic_string == NULL || encInfo == NULL)
        return e_failure;

    char buffer[8];

    for (int i = 0; magic_string[i] != '\0'; i++)
    {
        if (fread(buffer, 1, 8, encInfo->fptr_src_image) != 8)
            return e_failure;

        if (encode_byte_to_lsb(magic_string[i], buffer) != e_success)
            return e_failure;

        if (fwrite(buffer, 1, 8, encInfo->fptr_stego_image) != 8)
            return e_failure;
    }

    return e_success;
}

Status encode_secret_file_extn_size(int size, EncodeInfo *encInfo)
{
    unsigned char buffer[32];

    if (size < 0 || fread(buffer, 1, 32, encInfo->fptr_src_image) != 32)
        return e_failure;

    if (encode_size_to_lsb(size, (char *)buffer) != e_success)
        return e_failure;

    if (fwrite(buffer, 1, 32, encInfo->fptr_stego_image) != 32)
        return e_failure;

    return e_success;
}

Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)
{
    char buffer[8];

    for (int i = 0; file_extn[i] != '\0'; i++)
    {
        // Read 8 bytes from source image
        if (fread(buffer, 1, 8, encInfo->fptr_src_image) != 8)
        {
            return e_failure;
        }

        // Encode one extension character into the image
        if (encode_byte_to_lsb(file_extn[i], buffer) != e_success)
        {
            return e_failure;
        }

        // Write modified bytes to destination image
        if (fwrite(buffer, 1, 8, encInfo->fptr_stego_image) != 8)
        {
            return e_failure;
        }
    }

    return e_success;
}

Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    unsigned char buffer[32];

    if (file_size < 0 || file_size > 2147483647L)
        return e_failure;

    if (fread(buffer, 1, 32, encInfo->fptr_src_image) != 32)
        return e_failure;

    if (encode_size_to_lsb((int)file_size, (char *)buffer) != e_success)
        return e_failure;

    if (fwrite(buffer, 1, 32, encInfo->fptr_stego_image) != 32)
        return e_failure;

    return e_success;
}

Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char ch;
    char buffer[8];

    // Move pointer to beginning of secret file
    rewind(encInfo->fptr_secret);

    // Repeat for every byte in the secret file
    for (long i = 0; i < encInfo->size_secret_file; i++)
    {
        // Read one byte from secret file
        if (fread(&ch, 1, 1, encInfo->fptr_secret) != 1)
        {
            return e_failure;
        }

        // Read 8 bytes from the source image
        if (fread(buffer, 1, 8, encInfo->fptr_src_image) != 8)
        {
            return e_failure;
        }

        // Encode secret byte into image bytes
        if (encode_byte_to_lsb(ch, buffer) != e_success)
        {
            return e_failure;
        }

        // Write modified bytes to destination image
        if (fwrite(buffer, 1, 8, encInfo->fptr_stego_image) != 8)
        {
            return e_failure;
        }
    }

    return e_success;
}

Status encode_byte_to_lsb(char data, char *image_buffer)
{
    unsigned char ch = (unsigned char)data;

    for (int i = 7; i >= 0; i--)
    {
        int get_bit = (ch >> i) & 1;

        image_buffer[7 - i] =
            (image_buffer[7 - i] & ~1) | get_bit;
    }

    return e_success;
}

Status encode_size_to_lsb(int size, char *imageBuffer)
{
    // Write logic to encode the int
    if (size < 0 || imageBuffer == NULL)
    {
        return e_failure;
    }

    unsigned int value = (unsigned int)size;
    unsigned char *image = (unsigned char *)imageBuffer;

    // Encode 32 bits, most significant bit first
    for (int i = 31; i >= 0; i--)
    {
        // Extract one bit from the integer
        int bit = (value >> i) & 1U;

        // Clear image byte's LSB
        image[31 - i] &= 0xFE;

        // Insert the size bit
        image[31 - i] |= (unsigned char)bit;
    }

    return e_success;
}

Status encode_data_to_image(char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image)
{
    if (data == NULL || size < 0 || fptr_src_image == NULL || fptr_stego_image == NULL)
        return e_failure;

    unsigned char image_buffer[8];

    for (int i = 0; i < size; i++)
    {
        if (fread(image_buffer, 1, 8, fptr_src_image) != 8)
            return e_failure;

        if (encode_byte_to_lsb(data[i], (char *)image_buffer) != e_success)
            return e_failure;

        if (fwrite(image_buffer, 1, 8, fptr_stego_image) != 8)
            return e_failure;
    }

    return e_success;
}

Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    char ch;

    while (fread(&ch, 1, 1, fptr_src) == 1)
    {
        if (fwrite(&ch, 1, 1, fptr_dest) != 1)
        {
            return e_failure;
        }
    }

    if (ferror(fptr_src))
    {
        return e_failure;
    }

    return e_success;
}