/*
 ============================================================================
 Name        : MP3 Tag Reader & Editor
 Author      : K.Bhavani Sankar 
 Description : A command-line utility in C to read and edit ID3v2 tags in MP3 files.
               It allows users to view all tag information or edit specific tags
               such as Title, Artist, Album, Year, Genre, and Comment.

 Features:
   - View all MP3 tag details
   - Edit specific tag fields using modifiers
   - Help menu for usage instructions

 Usage:
   - View: ./a.out -v <filename>
   - Edit: ./a.out -e <filename> <modifier> <new_content>
   - Help: ./a.out -h

 Modifiers for editing tags:
   - -t : Title
   - -a : Artist
   - -A : Album
   - -y : Year
   - -C : Genre
   - -c : Comment

 Dependencies:
   - mp3tagreader.h (defines viewpart() and edit() functions)

 Notes:
   - Only ID3v2 tags are supported.
   - Make sure the MP3 file exists and is accessible.
   - Tags are edited directly in the file.

 ============================================================================
*/


#include <stdio.h>
#include<string.h>
#include "mp3tagreader.h"

void display_help()
{
    // printf("Usage: ./a.out <option> <filename> [modifier] [new_content]\n");
    printf("---------------------------------------\n");
    printf("MP3 Tag Reader & Editor for ID3v2 :\n");
    printf("---------------------------------------\n");
    printf("Options:\n");
    printf("View all tag details:  -v <filename>\n");
    printf("Edit a specific tag :  -e <filename> <mod> <content> \n");
    printf("Modifiers for editing tags:\n");
    printf("  -t : Title\n");
    printf("  -a : Artist\n");
    printf("  -A : Album\n");
    printf("  -y : Year\n");
    printf("  -C : Genre\n");
    printf("  -c : Comment\n");
    printf("  -h : Display this help menu\n");
    printf("-----------------------------------------------------------\n");
}

int main(int argc, char *argv[])
{

    if(argc < 3)
    {
        printf("Pass Required number of Arguments\n");
        return 0;
    }
    if (strcmp(argv[1],"-v")==0 && argc == 3) 
    {
        viewpart(argv[2]);
    }
    else if(strcmp(argv[1],"-e")==0 && argc ==5)
    {
        edit(argv[2],argv[3],argv[4]);
    }
    else if(strcmp(argv[1],"-h")==0 && argc ==3)
    {
        display_help();
    }
    else
    {
        printf("Invalid Command\n");
    }
}
