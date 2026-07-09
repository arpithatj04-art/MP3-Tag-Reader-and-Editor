#include <stdio.h>
#include "view.h"
#include "enum.h"
#include <string.h>
#include <stdlib.h>

//macros for colour code
#define RED "\033[31m"
#define GREEN "\033[38:5:22m"
#define YELLOW "\033[38:5:178m"
#define PPL "\033[35m"
#define RESET "\033[0m"
#define BLUE "\033[38:5:98m"

// Validate command line arguments
Status read_and_validate_view_args(int argc, char *argv[], ViewInfo *viInfo)
{
    // Check for extra arguments
    if(argc>3)
    {
        printf(RED "Please pass exactly 3 arguments for view part.\n" RESET);
        return e_failure;
    }
    // Verify MP3 file extension
    if(strstr(argv[2], ".mp3") != NULL)
    {
        printf(GREEN ".mp3 present\n" RESET);
        viInfo->mp3_fname = argv[2];
    }
    else
    {
        printf(RED ".mp3 not present\n" RESET);
        return e_failure;
    }
    return e_success;
}

// Execute view operation
Status enter_view_part(ViewInfo *viInfo)
{
    printf(YELLOW "<------Started viewing------>\n" RESET);
    if(open_mp3_file(viInfo) == e_success)
    {
        printf(GREEN "mp3 file opened successfully\n" RESET);
    }
    else
    {
        printf(RED "mp3 file did not opened successfully\n" RESET);
        return e_failure;
    }
    //printf("%lu\n", ftell(viInfo->fptr_mp3_file));


    viInfo->temp = get_bytes(3, viInfo);
    //printf("%s\n", temp);
     // Verify MP3 signature
    if(strcmp(viInfo->temp, "ID3") == 0)
    {
        printf(BLUE "Passed file: MP3 file\n" RESET);
    }
    else
    {
        printf(RED "Passed file: not a MP3 file\n" RESET);
        free(viInfo->temp);
        return e_failure;
    }
    free(viInfo->temp);
    //printf("%lu\n", ftell(viInfo->fptr_mp3_file));

        // Read MP3 version
    unsigned int version = get_size(2, viInfo);
    //printf("%u\n", version);
    // Check supported version
    if(version == 3)
    {
        printf(BLUE "Passed file version: ID3v2.3\n" RESET);
    }
    else if(version == 4)
    {
        printf(BLUE "Passed file version: ID3v2.4\n" RESET);
        return e_failure;
    }
    else
    {
        printf(RED "Passed file version: not ID3v2.4\n" RESET);
        return e_failure;
    }
    //printf("%lu\n", ftell(viInfo->fptr_mp3_file));

    // Skip remaining header bytes
    if(skip_bytes(5, viInfo->fptr_mp3_file) == e_success)
    {
        printf(GREEN "Header skipped successfully\n" RESET);
    }
    else
    {
        printf(RED "Header did not skipped successfully\n" RESET);
        return e_failure;
    }
    //printf("%lu\n", ftell(viInfo->fptr_mp3_file));

    // Read MP3 metadata tags
    if(get_mp3_tag_info(viInfo) == e_success)
    {
        printf(PPL "MP3 tag readed successfully\n" RESET);
    }
    else
    {
        printf(RED "MP3 tag readed unsuccessfully\n" RESET);
        return e_failure;
    }

    return e_success;
}

// Open MP3 file
Status open_mp3_file(ViewInfo *viInfo)
{
    // Open file in read mode
    viInfo->fptr_mp3_file = fopen(viInfo->mp3_fname, "r");
    // Check file opening status
    if(viInfo->fptr_mp3_file == NULL)
    {
        perror(RED "Error" RESET);
        return e_failure;
    }
    else
        return e_success;
}

// Read specified bytes from file
char *get_bytes(int size, ViewInfo *viInfo)
{
    // Allocate memory
    char *sig = malloc(size+1);
    fread(sig, size, 1, viInfo->fptr_mp3_file);
    // Add string terminator
    sig[size] = '\0';
    //printf("%lu\n", ftell(viInfo->fptr_mp3_file));
    return sig;
}

// Read integer value from file
unsigned int get_size(int size, ViewInfo *viInfo)
{
     // Read size bytes
    unsigned int ver;
    fread(&ver, size, 1, viInfo->fptr_mp3_file);
    return ver;
}

// Skip bytes in file
Status skip_bytes(int size, FILE *fptr_mp3_file)
{
    // Move file pointer
    fseek(fptr_mp3_file, size, SEEK_CUR);
    //printf("%lu\n", ftell(viInfo->fptr_mp3_file));
    return e_success;
}

// Read all metadata frames
Status get_mp3_tag_info(ViewInfo *viInfo)
{
    // Process 7 metadata frames
    for(int i=0; i<7; i++)
    {
        // Read frame ID
        viInfo->temp = get_bytes(4, viInfo);
        // Artist frame
        if(strcmp(viInfo->temp, "TPE1") == 0)
        {
            printf(BLUE "Matadata found: Artist Name (TPE1)\n" RESET);
            if(metadata_function(viInfo) == e_success)
            {
                printf(GREEN "----------------------------------------------------\n" RESET);
            }
            else
            {
                printf(RED "Matadata not found\n" RESET);
                return e_failure;
            }
        }
        // Title frame
        else if(strcmp(viInfo->temp, "TIT2") == 0)
        {
            printf(BLUE "Matadata found: Song Title (TIT2)\n" RESET);
            if(metadata_function(viInfo) == e_success)
            {
                printf(GREEN "----------------------------------------------------\n" RESET);
            }
            else
            {
                printf(RED "Matadata not found\n" RESET);
                return e_failure;
            }
        }
        // Album frame
        else if(strcmp(viInfo->temp, "TALB") == 0)
        {
            printf(BLUE "Matadata found: Album Name (TALB)\n" RESET);
            if(metadata_function(viInfo) == e_success)
            {
                printf(GREEN "----------------------------------------------------\n" RESET);
            }
            else
            {
                printf(RED "Matadata not found\n" RESET);
                return e_failure;
            }
        }
        // Year frame
        else if(strcmp(viInfo->temp, "TYER") == 0)
        {
            printf(BLUE "Matadata found: Year (TYER)\n" RESET);
            if(metadata_function(viInfo) == e_success)
            {
                printf(GREEN "----------------------------------------------------\n" RESET);
            }
            else
            {
                printf(RED "Matadata not found\n" RESET);
                return e_failure;
            }
        }
        // Genre frame
        else if(strcmp(viInfo->temp, "TCON") == 0)
        {
            printf(BLUE "Matadata found: Genre (TCON)\n" RESET);
            if(metadata_function(viInfo) == e_success)
            {
                printf(GREEN "----------------------------------------------------\n" RESET);
            }
            else
            {
                printf(RED "Matadata not found\n" RESET);
                return e_failure;
            }
        }
        // Comment frame
        else if(strcmp(viInfo->temp, "COMM") == 0)
        {
            printf(BLUE "Matadata found: Comment (COMM)\n" RESET);
            if(metadata_function(viInfo) == e_success)
            {
                printf(GREEN "----------------------------------------------------\n" RESET);
            }
            else
            {
                printf(RED "Matadata not found\n" RESET);
                return e_failure;
            }
        }
        // Image frame
        else if(strcmp(viInfo->temp, "APIC") == 0)
        {
            if(apic_function(viInfo) == e_success)
            {
                printf(BLUE "APIC Image Found\n" RESET);
            }
            else
            {
                printf(RED "Image not found\n" RESET);
                return e_failure;
            }
            
            //printf("current position = %ld\n", ftell(viInfo->fptr_mp3_file));
            //fseek(viInfo->fptr_mp3_file, 0, SEEK_END);
            //printf("file size = %ld\n", ftell(viInfo->fptr_mp3_file));
            //return e_success;
        }
    }
    return e_success;
}

// Process text metadata
Status metadata_function(ViewInfo *viInfo)
{   
    // Read frame size
    viInfo->b_e_content_size = get_size(4, viInfo);
    // Convert byte order
    viInfo->l_e_content_size = size_convertion(sizeof(viInfo->b_e_content_size), viInfo);
    //printf("%u\n", viInfo->l_e_content_size);

    // Skip frame flags
    skip_bytes(3, viInfo->fptr_mp3_file);
    //printf("%lu\n", ftell(viInfo->fptr_mp3_file));

    // Read metadata content
    viInfo->temp = get_bytes(viInfo->l_e_content_size-1, viInfo);
    // Display metadata value
    printf("%s\n", viInfo->temp);
    
    // Free allocated memory
    free(viInfo->temp);
    return e_success;
}

// Process image metadata
Status apic_function(ViewInfo *viInfo)
{
    printf(BLUE "Matadata found: Image (APIC)\n" RESET);
    // Read image frame size
    viInfo->b_e_content_size = get_size(4, viInfo);

     // Convert byte order
    viInfo->l_e_content_size = size_convertion(sizeof(viInfo->b_e_content_size), viInfo);
    
    // Skip frame flags
    skip_bytes(3, viInfo->fptr_mp3_file);

    // Read MIME type
    viInfo->mime_type = get_mime_type(viInfo);
    printf(BLUE "MIME name: %s\n", viInfo->mime_type);
    viInfo->mime_length = strlen(viInfo->mime_type) + 1;
    //printf("%d\n", viInfo->mime_length);

    // Create image file based on format
    if(strcmp(viInfo->mime_type, "image/jpeg") == 0)
    {
        strcpy(viInfo->image_fname, "image.jpg");
        viInfo->fptr_image_file = fopen(viInfo->image_fname, "w");
    }
    else if(strcmp(viInfo->mime_type, "image/png") == 0)
    {
        strcpy(viInfo->image_fname, "image.png");
        viInfo->fptr_image_file = fopen(viInfo->image_fname, "w");
    }

    // Skip picture type byte
    if(skip_bytes(1, viInfo->fptr_mp3_file) == e_success)
    {
        printf(GREEN "1 byte skipped successfully\n" RESET);
    }
    else
    {
        printf(RED "1 byte not skipped successfully\n" RESET);
        return e_failure;
    }

     // Read image description
    viInfo->description = get_mime_type(viInfo);
    printf(BLUE "Description: %s\n", viInfo->description);
    viInfo->description_length = strlen(viInfo->description) + 1;
    //printf("%d\n", viInfo->description_length);

     // Extract image bytes
    if(copy_image_bytes(viInfo) == e_success)
    {
        printf(GREEN "Bytes copied successfully\n" RESET);
    }
    else
    {
        printf(RED "Bytes copied unsuccessfully\n" RESET);
        return e_failure;
    }
    return e_success;
}

// Convert big-endian to little-endian
unsigned int size_convertion(int s, ViewInfo *viInfo)
{
    char *ptr = (char *)&viInfo->b_e_content_size;
    // Reverse byte order
    for(int i=0;i<s/2;i++)
    {
        char temp = ptr[i];            //logic to swap
        ptr[i] = ptr[s-1-i];
        ptr[s-1-i] = temp;
    }
    return viInfo->b_e_content_size;
}

// Read null-terminated string
char *get_mime_type(ViewInfo *viInfo)
{
    static char mime[10];
    int i=0;
    char ch = 1;
    // Read until null character
    while(ch != '\0')
    {
        fread(&ch, 1, 1, viInfo->fptr_mp3_file);
        mime[i++]=ch;
    }
    return mime;
}

// Copy image data to file
Status copy_image_bytes(ViewInfo *viInfo)
{
    // Calculate image size
    int size = viInfo->l_e_content_size - 1 - viInfo->mime_length - 1 - viInfo->description_length;
    // Allocate image buffer
    char *buffer = malloc(size);
    // Read image data
    fread(buffer, 1, size, viInfo->fptr_mp3_file);
    // Write image data
    fwrite(buffer, 1, size, viInfo->fptr_image_file);
    // Free buffer memory
    free(buffer);
    return e_success;
}