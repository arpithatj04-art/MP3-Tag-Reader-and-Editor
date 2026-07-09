
/*

Name        :   Arpitha T J

Description :   Implementation of an MP3 Tag Reader and Editor

```
            The main objective of this project is to develop a simple MP3 metadata management system that allows users to view and edit ID3v2.3 tags of MP3 files.

            This project supports reading and modifying metadata fields such as Song Title, Artist Name, Album Name, Year, Genre, Comment, and Album Art (APIC). It validates MP3 files, extracts metadata information, updates selected tags, and saves the modified data back into the MP3 file using file handling concepts in C.

            Managing MP3 metadata manually is difficult and time-consuming. This project provides an efficient solution for organizing and updating MP3 file information using structures, file operations, dynamic memory allocation, and binary file handling in C.
```

Date        :   07-06-2026

*/



#include <stdio.h>
#include "view.h"
#include "edit.h"                       // Include edit function declarations
#include "enum.h"                       // Include enum definitions
#include <string.h>

//macros for colour code
#define RED "\033[31m"
#define GREEN "\033[38:5:22m"
#define YELLOW "\033[38:5:178m"
#define PPL "\033[35m"
#define RESET "\033[0m"
#define BLUE "\033[38:5:98m"

int main(int argc, char **argv)
{
    // Check whether minimum arguments are passed
    //printf("%d\n", argc);
    if(argc<2)
    {
        printf(RED "\nPlease pass -v Or -e with ./a.out.\n\n" RESET);
        return e_failure;
    }

    // Check if user selected view operation
    if(check_operation_type(argv) == e_view)
    {
        printf(PPL "\nYou choosed the view part...\n" RESET);

         // Verify MP3 filename is provided
        if(argc<3)
        {
            printf(RED "Please pass mp3 file after -v for view part.\n\n" RESET);
            return e_failure;
        }

        ViewInfo viInfo;

        //Validate view arguments
        if(read_and_validate_view_args(argc, argv, &viInfo) == e_success)
        {
            // Execute view functionality
            printf(BLUE "Read and validate successfull\n" RESET);
            if(enter_view_part(&viInfo) == e_success)
            {
                printf(YELLOW "View part successful...:)\n\n" RESET);
                return e_success;
            }
            else
            {
                printf(RED "View part unsuccessful...:(\n\n" RESET);
                return e_failure;
            }
        }
        else
        {
            printf(RED "Read and validate unsuccessfull\n\n" RESET);
            return e_failure;
        }
        return e_success;
    }

    // Check if user selected edit operation
    else if(check_operation_type(argv) == e_edit)
    {
        printf(PPL "\nYou choosed the edit part...\n" RESET);

        // Verify metadata tag is provided
        if(argc<3)
        {
            printf(RED "Please pas matadata key(which ypu want to edit) as 3rd argument after -e argument.\n-t : Song Title edit\n-a : Artist Name edit\n-A : Album Name edit (TALB)\n-y : Year edit\n-C : Genere edit\n-c : Comment edit\n-i : Image edit\n\n" RESET);
            return e_failure;
        }

        EditInfo edInfo;              // Structure to store edit information

        if(read_and_validate_edit_args(argc, argv, &edInfo) == e_success)
        {
            printf(BLUE "Read and validate successfull\n" RESET);
            // Execute edit functionality
            if(do_edit(&edInfo) == e_success)
            {
                printf(YELLOW "Edit part successful...:)\n\n" RESET);
                return e_success;
            }
            else
            {
                printf(RED "Edit part unsuccessful...:(\n\n" RESET);
                return e_failure;
            }
        }
        // Handle invalid command-line arguments
        else
        {
            printf(RED "Read and validate unsuccessfull\n\n" RESET);
            return e_failure;
        }
        return e_success;
    }
    // Determine the operation type from command-line arguments
    else
    {
        printf(RED "\nInvalid Arguments...!\n" RESET);
        printf(PPL "For view part : ./a.out -v <filename>.mp3\nFor edit part : ./a.out -e -<modify_tag> ""<modify_data>"" <filename>.mp3\n\n" RESET);
        return e_failure;
    }
    
}

OperationType check_operation_type(char *argv[])
{
    if(strcmp(argv[1], "-v")== 0)
    {
        return e_view;
    }
    else if(strcmp(argv[1], "-e")== 0)
    {
        return e_edit;
    }
    else
    {
        return e_unsupported;
    }
}
