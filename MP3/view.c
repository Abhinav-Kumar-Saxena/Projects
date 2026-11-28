#include <stdio.h>
#include <string.h>
#include<stdlib.h>
#include "view_and_edit.h"


 unsigned int BtoL_endian(unsigned char *size_of_tag)
    {
        // Convert 4-byte tag size from big-endian to normal integer value.
        return ((unsigned int)size_of_tag[0] << 24) |
               ((unsigned int)size_of_tag[1] << 16) |
               ((unsigned int)size_of_tag[2] << 8) |
               (unsigned int)size_of_tag[3];
    }

int validate_view(char *file)
{
    // Make sure the path is not empty.
    if (file == NULL)
    {
        printf("File not found\n");
        return 0;
    }

    // Check that the file looks like an MP3 file.
    if (strstr(file, ".mp3") == NULL)
    {
        printf("Invalid input\n");
        return 0;
    }

    return 1;
}

int view_data(char *file)
{
    // Open the MP3 file in binary mode for reading raw tag bytes.
    FILE *fptr = fopen(file, "rb");

    if (fptr == NULL)
    {
        printf("The file is not present.\n");
        return 0;
    }

    // Read the first 3 bytes of the ID3 header and check the tag name.
    char id[4];
    if (fread(id, 1, 3, fptr) != 3)
    {
        printf("Invalid file\n");
        fclose(fptr);
        return 0;
    }
    id[3] = '\0'; // Add the ending null byte to make it a valid string.

    // ID3 files start with the text "ID3".
    if (strcmp(id, "ID3") != 0)
    {
        printf("ID missmatch\n");
        fclose(fptr);
        return 0;
    }

    // Read the ID3 version bytes (major and minor versions).
    char verson[2];
    if (fread(verson, 1, 2, fptr) != 2)
    {
        printf("Invalid verson\n");
        fclose(fptr);
        return 0;
    }

    // Print a simple header for the MP3 tag viewer.
    printf("<------------------------------------------------------------->\n");
    printf("<-------------------MP3 TAG READER---------------------------->\n");
    printf("<------------------------------------------------------------->\n");

    printf("ID3 Version: %d.%d\n", verson[0], verson[1]);

    // Skip the remaining header bytes before reading frame data.
    fseek(fptr, 5, SEEK_CUR);

    int c = 0;

    // Loop over tag frames and read the important metadata fields.
    while (c < 6)
    {
        char tag_id[5];
        if (fread(tag_id, 1, 4, fptr) != 4)
        {
            break;
        }
        tag_id[4] = '\0';

        // Stop if the frame ID is empty.
        if (tag_id[0] == '\0')
        {
            printf("Error invalid tag id\n");
            break;
        }

        unsigned char size_of_tag[4];

        // Read how long the current frame data is.
        if (fread(size_of_tag, 1, 4, fptr) != 4)
        {
            printf("Size is not exact.\n");
            break;
        }

        // Convert the 4-byte tag length from ID3 big-endian format.
        unsigned int new_size = BtoL_endian(size_of_tag);

        // Skip 2 status bytes that are not needed for the text data.
        fseek(fptr, 2, SEEK_CUR);

        // Allocate memory to hold the frame content.
        char *str = malloc(new_size + 1);
        if (str == NULL)
        {
            printf("memory aloocation failed\n");
            fclose(fptr);
            return 0;
        }

        fread(str, 1, new_size, fptr);
        str[new_size] = '\0';

        if (strcmp(tag_id,"TIT2")==0)
        {
            printf("TITLE --->%s\n",str+1);
            c++;
        }

        else if (strcmp(tag_id,"TYER")==0)
        {
            printf("YEAR--->%s\n",str+1);
            c++;
        }

        else if (strcmp(tag_id,"TALB")==0)
        {
            printf("ALBUM --->%s\n",str+1);
            c++;
        }

       else if (strcmp(tag_id,"TPE1")==0)
        {
            printf("ARTIST--->%s\n",str+1);
            c++;
        }

       else if (strcmp(tag_id,"TCON")==0)
        {
            printf("CONTENT --->%s\n",str+1);
            c++;
        }

       else if (strcmp(tag_id,"COMM")==0)
        {
            printf("COMMENT --->%s\n",str+1);
            c++;
        }
    
     
      free(str);
    }

      printf("<------------------------------------------------------------->\n");
      fclose(fptr);

      return 1;

    
}