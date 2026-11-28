/*
NAME - ABHINAV KUMAR SAXENA
DATE- 25/08/2026
Developed an MP3 Tag Reader and Editor in C to read and display MP3 metadata. 
Implemented functionality to edit and update data using file handling.
*/
#include <stdio.h>
#include <string.h>
#include "view_and_edit.h"

int main(int argc, char *argv[])
{

    if (argc < 2)
    {
        printf("Invalid input\n");
        printf("use -> (./a.out -h ) for help\n");
    }
    else if (argc == 2)
    {
        if ((strcmp(argv[1], "-h") == 0))
        {
            printf("\nINFO : Help Menu for Tag Reader and Editor:\n\n");

            printf("For Displaying Content :\n");
            printf("./a.out -v <file_name.mp3>\n\n");

            printf("For Editing :\n");
            printf("./a.out -e -t \"Enter_title\" <file_name.mp3>\n");
            printf("./a.out -e -y \"Enter_year\" <file_name.mp3>\n");
            printf("./a.out -e -a \"Enter_artist\" <file_name.mp3>\n");
            printf("./a.out -e -A \"Enter_album\" <file_name.mp3>\n");
            printf("./a.out -e -g \"Enter_content\" <file_name.mp3>\n");
            printf("./a.out -e -c \"Enter_comments\" <file_name.mp3>\n\n");
        }

        else
        {
            printf("Invalid formate.\n");
            printf("use -> (./a.out -h ) for help\n");
        }
    }
    else if (argc == 3)
    {

        if (strcmp(argv[1], "-v") == 0)
        {
            if (validate_view(argv[2]) == 0)
            {
                printf("Please enter a valid formate");
                return 0;
            }
            view_data(argv[2]);
        }
    }
    else if (argc == 5)
    {
        if (strcmp(argv[1], "-e") == 0)
        {
            if (strstr(argv[4], ".mp3") != NULL)
            {
                edit_mp3(argv[2], argv[3], argv[4]);
            }
            else
            {
                printf("Invalid file\n");
            }
        }
    }
    else 
    {
        printf("Invalid argument\n");
        printf("use -> (./a.out -h ) for help\n");
    }
}