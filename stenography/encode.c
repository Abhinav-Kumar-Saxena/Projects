#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "encode.h"
#include "types.h"
 // Validates input image, secret file, and output image filenames.
Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    if (strstr(argv[2], ".bmp"))
    {
        encInfo->src_image_fname = argv[2];
    }
    else
    {
        printf("Error enter write foramte\n ");

        return e_failure;
    }

    if (strstr(argv[3], ".txt"))
    {
        encInfo->secret_fname = argv[3];
    }
    else
    {
        printf("Error enter write foramte\n ");
        return e_failure;
    }

    if (argv[4] == NULL)
    {
        encInfo->stego_image_fname = "stego.bmp";
    }
    else
    {
        if (strstr(argv[4], ".bmp"))
        {
            encInfo->stego_image_fname = argv[4];
        }
        else
        {
            printf("Error enter write foramte\n ");
            return e_failure;
        }
    }

    return e_success;
}
  // Calculates BMP image capacity using its width and height
uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;

    if (fseek(fptr_image, 18, SEEK_SET) != 0)
    {
        return 0;
    }

    if (fread(&width, sizeof(width), 1, fptr_image) != 1)
    {
        return 0;
    }

    if (fread(&height, sizeof(height), 1, fptr_image) != 1)
    {
        return 0;
    }

    rewind(fptr_image);

    return width * height * 3;
}
// Opens the source image, secret file, and output image.
Status open_files(EncodeInfo *encInfo)
{

    // for source file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "rb");

    if (encInfo->fptr_src_image == NULL)
    {

        printf("Error unable to open file %s\n", encInfo->src_image_fname);

        return e_failure;
    }

    // for secret file

    encInfo->fptr_secret = fopen(encInfo->secret_fname, "rb");

    if (encInfo->fptr_secret == NULL)
    {
        printf("Error Unable to open the file %s\n", encInfo->secret_fname);

        return e_failure;
    }
    // for stego file

    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "wb");

    if (encInfo->fptr_stego_image == NULL)
    {
        printf("Error Unable to open the file %s\n", encInfo->stego_image_fname);

        return e_failure;
    }


    return e_success;
}
// Checks whether the source image has enough capacity to store the secret data.
Status check_capacity(EncodeInfo *encInfo)
{
    fseek(encInfo->fptr_secret, 0, SEEK_END);

    encInfo->size_secret_file = ftell(encInfo->fptr_secret);

    uint size_of_info = (strlen(encInfo->magicstr) * 8) + 32 +
                    (strlen(encInfo->extn_secret_file) * 8) + 32 +
                    32 + (ftell(encInfo->fptr_secret) * 8);

    rewind(encInfo->fptr_secret);

    uint image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);

    if (size_of_info * 8 <= image_capacity)
    {
        return e_success;
    }

    return e_failure;
}
 // Copies the 54-byte BMP header from the source image to the output image.
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{

    rewind(fptr_src_image);

    char arr[54];

   if(fread(arr, 54, 1, fptr_src_image) !=1 )
   {
    return e_failure;
   }

    if(fwrite(arr, 54, 1, fptr_dest_image) !=1)
    {
    return e_failure;
    }

    return e_success;
}
// Encodes a 32-bit integer into the LSBs of 32 image bytes.
void encode_int_image(char *arr, int data)
{
    for (int i = 0; i < 32; i++)
    {
        arr[i] = arr[i] & (~1);

      int get_bit = ((unsigned int)data >> (31 - i)) & 1;

        arr[i] = arr[i] | get_bit;
    }
}
 // Encodes the length of the magic string into the image.
Status encode_size_of_MS(EncodeInfo *encInfo)
{
    int size = strlen(encInfo->magicstr);
    char arr[32];

    if (fread(arr, 1, 32, encInfo->fptr_src_image) != 32)
    {
        return e_failure;
    }

    encode_int_image(arr, size);

    if (fwrite(arr, 1, 32, encInfo->fptr_stego_image) != 32)
    {
        return e_failure;
    }

    return e_success;
}
// Encodes the magic string into the image using LSB encoding.
Status encode_magic_string(EncodeInfo *encInfo)
{
    int size = strlen(encInfo->magicstr);
    char arr[8];

    for (int i = 0; i < size; i++)
    {
        if (fread(arr, 1, 8, encInfo->fptr_src_image) != 8)
        {
            return e_failure;
        }

        for (int j = 0; j < 8; j++)
        {
            arr[j] = arr[j] & (~1);

            int get_bit = ((unsigned char)encInfo->magicstr[i]
                          >> (7 - j)) & 1;

            arr[j] = arr[j] | get_bit;
        }

        if (fwrite(arr, 1, 8, encInfo->fptr_stego_image) != 8)
        {
            return e_failure;
        }
    }

    return e_success;
}
// Calls the function that encodes secret data into the image.
Status encode_data_to_image(char *data, int size, FILE *fptr_src_image, FILE *fptr_stego_image)
{
    encode_string_to_image(data, size, fptr_src_image, fptr_stego_image);

    return e_success;
}
// Encodes one character into the LSBs of 8 image bytes.
void encode_char_to_image(char *arr, char data)
{
    // Replace each LSB in the 8-byte block with one bit from the secret byte.
    for (int i = 0; i < 8; i++)
    {
        arr[i] = arr[i] & (~1);
        int get_bit = (data >> (7 - i)) & 1;
        arr[i] = arr[i] | get_bit;
    }
}
// Encodes a string character by character into the ima
void encode_string_to_image(const char *str, int len, FILE *fptr_src_image, FILE *fptr_stego_image)
{
    int i;
    char arr[8];

    for (i = 0; i < len; i++)
    {
        fread(arr, sizeof(char), 8, fptr_src_image);

        encode_char_to_image(arr, str[i]);

        fwrite(arr, sizeof(char), 8, fptr_stego_image);
    }
}
// Encodes the length of the secret file extension into the image.
Status encode_size_of_ext(EncodeInfo *EncodeInfo)
{
    int size = strlen(EncodeInfo->extn_secret_file);
    char arr[32];

    if (fread(arr, 1, 32, EncodeInfo->fptr_src_image) != 32)
    {
        return e_failure;
    }

    encode_int_image(arr, size);

    if (fwrite(arr, 1, 32, EncodeInfo->fptr_stego_image) != 32)
    {
        return e_failure;
    }

    return e_success;
}
 // Encodes the size of the secret file into the image.
Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    char arr[32];

    fread(arr, 1, 32, encInfo->fptr_src_image);

    encode_int_image(arr, file_size);
    
    fwrite(arr, 1, 32, encInfo->fptr_stego_image);

    return e_success;
}
// Reads the secret file and encodes its contents into the image.
Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char *data;

    data = malloc(encInfo->size_secret_file);

    if (data == NULL)
    {
        printf("Error: Memory allocation failed\n");
        return e_failure;
    }

    rewind(encInfo->fptr_secret);

    if (fread(data, sizeof(char), encInfo->size_secret_file, encInfo->fptr_secret) != encInfo->size_secret_file)
    {
        printf("Error: Unable to read secret file\n");
        free(data);
        return e_failure;
    }

    encode_data_to_image(data, encInfo->size_secret_file, encInfo->fptr_src_image, encInfo->fptr_stego_image);
    free(data);

    return e_success;
}
// Copies the remaining source image data into the output image.
Status copy_remaining_img_data(FILE *fptr_src_image, FILE *fptr_stego_image)
{
    char ch;

    while (fread(&ch, sizeof(char), 1, fptr_src_image) == 1)
    {
        fwrite(&ch, sizeof(char), 1, fptr_stego_image);
    }

    return e_success;
}

Status do_encoding(EncodeInfo *encInfo)
{
    if (open_files(encInfo) != e_success)
    {
        printf("Error opening files\n");
        return e_failure;
    }

    printf("Enter the MAGIC STRING less than 20 characters: ");

    if (scanf("%19s", encInfo->magicstr) != 1)
    {
        return e_failure;
    }

    if (check_capacity(encInfo) != e_success)
    {
        printf("Image capacity is insufficient\n");
        return e_failure;
    }

    if (copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image) != e_success)
    {
        printf("Header copy failed\n");
        return e_failure;
    }

    if (encode_size_of_MS(encInfo) != e_success)
    {
        printf("Magic string size encoding failed\n");
        return e_failure;
    }

    if (encode_magic_string(encInfo) != e_success)
    {
        printf("Magic string encoding failed\n");
        return e_failure;
    }

    if (encode_size_of_ext(encInfo) != e_success)
    {
        printf("Extension size encoding failed\n");
        return e_failure;
    }

    encode_string_to_image(encInfo->extn_secret_file, strlen(encInfo->extn_secret_file),encInfo->fptr_src_image,encInfo->fptr_stego_image);

    if (encode_secret_file_size(encInfo->size_secret_file, encInfo) == e_failure)
    {
        printf("Error: Failed to encode secret file size\n");
        return e_failure;
    }

    if (encode_secret_file_data(encInfo) == e_failure)
    {
        printf("Error: Failed to encode secret file data\n");
        return e_failure;
    }

    if (copy_remaining_img_data(encInfo->fptr_src_image, encInfo->fptr_stego_image) == e_failure)
    {
        printf("Error: Failed to copy remaining image data\n");
        return e_failure;
    }

    printf("Encoding steps completed successfully\n");
    return e_success;
}

