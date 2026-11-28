#include <stdio.h>
#include <string.h>

// Map CLI tag option to the MP3 frame ID.
void convert_tag(char *tag, char *arr)
{
    if (strcmp(tag, "-t") == 0)
        strcpy(arr, "TIT2");
    else if (strcmp(tag, "-a") == 0)
        strcpy(arr, "TPE1");
    else if (strcmp(tag, "-A") == 0)
        strcpy(arr, "TALB");
    else if (strcmp(tag, "-y") == 0)
        strcpy(arr, "TYER");
    else if (strcmp(tag, "-c") == 0)
        strcpy(arr, "COMM");
}

// Copy the MP3 header to the temp file.
void 
copy_header(FILE *fptr, FILE *temp)
{
    unsigned char arr[10];
    rewind(fptr);

    fread(arr, 1, 10, fptr);

    fwrite(arr, 1, 10, temp);
}

// Read a 32-bit frame size from big-endian bytes.
int big_to_little(FILE *fp, unsigned char *size)
{

    fread(size, 1, 4, fp);

    int frame_size = (size[0] << 24) |
                     (size[1] << 16) |
                     (size[2] << 8) |
                     size[3];

    return frame_size;
}

// Read the text encoding byte for the frame.
unsigned char e_encoding(FILE *fptr)
{

    unsigned char arr;
    fread(&arr, 1, 1, fptr);

    return arr;
}

// Read a frame payload into a string buffer.
void e_read_content(FILE *fp, char *data, int size)
{

    fread(data, 1, size, fp);

    data[size] = '\0';
}

// Write a 32-bit value in big-endian format.
void little_to_big(int value, unsigned char *size)
{

    size[0] = (value >> 24) & 0xFF;
    size[1] = (value >> 16) & 0xFF;
    size[2] = (value >> 8) & 0xFF;
    size[3] = value & 0xFF;
}

// Copy the remaining bytes after the edited frame.
void copy_ramaining(FILE *fp, FILE *temp)
{

    unsigned char buffer[1024];

    int bytes;

    while ((bytes = fread(buffer, 1, sizeof(buffer), fp)) > 0)
        {
            fwrite(buffer, 1, bytes, temp);
        }
}

// Edit the chosen MP3 tag and save the updated file.
void edit_mp3(char *opt, char *new, char *filename)
{
    char tag[5];

    convert_tag(opt, tag); // convert the given tag to the real ID

    FILE *fptr = fopen(filename, "rb"); // open the original MP3 file

    if (fptr == NULL)
    {
        printf("File opening is not succesfull\n");
        return;
    }

    FILE *temp = fopen("temp.mp3", "wb"); // opening a temporary file in write mode
    if (temp == NULL)
    {
        printf("File opening is not succesfull\n");
        fclose(fptr);
        return;
    }

    copy_header(fptr, temp); // for copy header data in temp file

    fseek(fptr, 10, SEEK_SET);

    while (1)
    {
        char r_tag[5]; // for reading the tag form file

        fread(r_tag, 1, 4, fptr);
        r_tag[4] = '\0';

        unsigned char size_bytes[4];
        int size = big_to_little(fptr, size_bytes); // for converting the endian system

        unsigned char flag[2];
        fread(flag, 1, 2, fptr); // reading the flag

        if (strcmp(tag, r_tag) == 0)
        {
            unsigned char enc = e_encoding(fptr);

            char content[size];
            e_read_content(fptr, content, size - 1);

            int new_size = strlen(new) + 1;

            unsigned char new_size_bytes[4];

            little_to_big(new_size, new_size_bytes);

            // printf("old content: %s \n",content);

            // printf("edit content: %s \n",new);

            fwrite(r_tag, 1, 4, temp);

            fwrite(new_size_bytes, 1, 4, temp);

            fwrite(flag, 1, 2, temp);

            fwrite(&enc, 1, 1, temp);

            fwrite(new, 1, strlen(new), temp);

            copy_ramaining(fptr, temp);

            break;
        }
        else{
             fwrite(r_tag, 1, 4, temp);

            fwrite(size_bytes, 1, 4, temp);

            fwrite(flag, 1, 2, temp);
            
            unsigned char data[size];

        fread(data,1,size,fptr);

        fwrite(data , 1, size , temp);
        }
    }

    fclose(fptr);
    fclose(temp);

    remove(filename);
    rename("temp.mp3", filename);
    printf("Editing completed  successfully....!\n");
}