// Header inclusion
#include <stdio.h>
#include "edit.h"
#include "enum.h"
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

//macros for colour code
#define RED "\033[31m"
#define GREEN "\033[38:5:22m"
#define YELLOW "\033[38:5:178m"
#define PPL "\033[35m"
#define RESET "\033[0m"
#define BLUE "\033[38:5:98m"

// Validate edit command line arguments
Status read_and_validate_edit_args(int argc, char *argv[], EditInfo *edInfo)
{
    // Initialize image file pointer
    edInfo->fptr_mod_image_file = NULL;
    // Check argument count
    if(argc>5)
    {
        printf(RED "Pass exactly 5 arguments.\n" RESET);
        return e_failure;
    }

    // Identify metadata tag
    if(strcmp(argv[2], "-t") == 0)
    {
        printf(BLUE "You choosed : To Edit Song Title.\n" RESET);
        // Store selected tag
        strcpy(edInfo->modify_tag, "TIT2");
    }
    else if(strcmp(argv[2], "-a") == 0)
    {
        printf(BLUE "You choosed : To Edit Artist Name.\n" RESET);
        strcpy(edInfo->modify_tag, "TPE1");
    }
    else if(strcmp(argv[2], "-A") == 0)
    {
        printf(BLUE "You choosed : To Edit Album Name.\n" RESET);
        strcpy(edInfo->modify_tag, "TALB");
    }
    else if(strcmp(argv[2], "-y") == 0)
    {
        printf(BLUE "You choosed : To Edit Year.\n" RESET);
        strcpy(edInfo->modify_tag, "TYER");
    }
    else if(strcmp(argv[2], "-C") == 0)
    {
        printf(BLUE "You choosed : To Edit Genere.\n" RESET);
        strcpy(edInfo->modify_tag, "TCON");
    }
    else if(strcmp(argv[2], "-c") == 0)
    {
        printf(BLUE "You choosed : To Edit Comment.\n" RESET);
        strcpy(edInfo->modify_tag, "COMM");
    }
    else if(strcmp(argv[2], "-i") == 0)
    {
        printf(BLUE "You choosed : To Edit Image.\n" RESET);
        strcpy(edInfo->modify_tag, "APIC");
    }
    else
    {
        printf(RED "Passed 3rd argument is Invalid.\n" GREEN);
        return e_failure;
    }

    if(argc<4)
    {
        printf(RED "Should pass modification data as 4th argument.\n" RESET);
        return e_failure;
    }
    else
    {
        if(strcmp(argv[2], "-i") == 0)
        {
            // Validate image extension
            if(strstr(argv[3], ".jpg") != NULL)
            {
                printf(GREEN ".jpg image file present\n" RESET);
                edInfo->mod_image_fname = argv[3];
                strcpy(edInfo->mime_type, "image/jpeg");
                
            }
            else if(strstr(argv[3], ".png") != NULL)
            {
                printf(GREEN ".png image file present\n" RESET);
                edInfo->mod_image_fname = argv[3];
                strcpy(edInfo->mime_type, "image/png");
            }
            else
            {
                printf(RED ".png or .jpg image file not passed\n" RESET);
                return e_failure;
            }
        }
        else
        {
            printf(GREEN "Modification data found.\n" RESET);
            // Allocate memory for new metadata
            edInfo->modify_data=malloc(strlen(argv[3])+1);
            if(edInfo->modify_data == NULL)
            {
                printf("Memory allocation failed\n");
                return e_failure;
            }
            strcpy(edInfo->modify_data, argv[3]);
        }
    }

    if(argc<5)
    {
        printf(RED "Please pass the mp3 file which you want to edit as 5th argument.\n" RESET);
        return e_failure;
    }
    // Validate MP3 file
    if(strstr(argv[4], ".mp3") != NULL)
    {
        printf(GREEN ".mp3 present\n" RESET);
        edInfo->ed_mp3_fname = argv[4];
    }
    else
    {
        printf(RED ".mp3 not present\n" RESET);
        return e_failure;
    }
    
    return e_success;
}

// Perform metadata editing operation
Status do_edit(EditInfo *edInfo)
{
    // Start edit operation
    printf(YELLOW "<------Started doing edit------>\n" RESET);
    // Open required files
    if(open_files(edInfo) == e_success)
    {
        printf(BLUE "Files opened successfully\n" RESET);
    }
    else
    {
        printf(RED "Files did not opened successfully\n" RESET);
        return e_failure;
    }

    // Copy MP3 header
    if(copy_bytes(10, edInfo) == e_success)
    {
        printf(GREEN "Header bytes copied successfully\n" RESET);
    }
    else
    {
        printf(RED "Header bytes did not copied successfully\n" RESET);
        return e_failure;
    }


    for(int i=0; i<7; i++)
    {
        // Read current frame tag
        if(strcmp(read_bytes(4, edInfo), edInfo->modify_tag) == 0)
        {
            // Check tag match
            // Handle APIC image frame
            if(strcmp(edInfo->modify_tag, "APIC") == 0)
            {
                printf(BLUE "Extracted tag is APIC that is matched with modify tag\n" RESET);
                fseek(edInfo->fptr_ed_mp3_file, -4, SEEK_CUR);

                // Copy frame ID
                if(copy_bytes(4, edInfo) == e_success)
                {
                    printf(GREEN "Tag 4 bytes copied successfully\n" RESET);
                }
                else
                {
                    printf(RED "Tag 4 bytes did not copied successfully\n" RESET);
                    return e_failure;
                }

                //get 4 byte size from input file
                edInfo->b_e_data_size = read_size(4, edInfo);
                edInfo->l_e_data_size = size_convert(sizeof(edInfo->b_e_data_size), edInfo, edInfo->b_e_data_size);

                // Open new image file
                edInfo->fptr_mod_image_file = fopen(edInfo->mod_image_fname, "r");
                if(edInfo->fptr_mod_image_file == NULL)
                {
                    perror(RED "Error" RESET);
                    return e_failure;
                }
                else
                    printf(GREEN "New image file is opened\n" RESET);

                //input image size check
                fseek(edInfo->fptr_mod_image_file, 0, SEEK_END);
                long img_size = ftell(edInfo->fptr_mod_image_file);
                rewind(edInfo->fptr_mod_image_file);

                // Validate image size
                if(img_size > (500 * 1024))
                {
                    printf(RED "Error: Image size is %.2f KB\n" RESET,
                        (float)img_size / 1024);

                    printf(YELLOW "Please upload an image smaller than 500 KB\n" RESET);

                    fclose(edInfo->fptr_mod_image_file);
                    return e_failure;
                }

                //copy new size to temp file
                fseek(edInfo->fptr_mod_image_file, 0, SEEK_END);
                edInfo->new_image_size=ftell(edInfo->fptr_mod_image_file);
                // Calculate new APIC frame size
                edInfo->l_e_mod_size = ftell(edInfo->fptr_mod_image_file) + 1 + (strlen(edInfo->mime_type) + 1) + 1 + 6;
                //edInfo->l_e_mod_size = 1 + strlen(edInfo->mime_type) + 1 + 1 + edInfo->old_desc_length + edInfo->new_image_size;                                          
                rewind(edInfo->fptr_mod_image_file);
                edInfo->b_e_mod_size = size_convert(sizeof(edInfo->l_e_mod_size), edInfo, edInfo->l_e_mod_size);

                // Write updated frame size
                if(copy_new_size(edInfo) == e_success)
                {
                    printf(GREEN "New size (4 bytes) copied successfully\n" RESET);
                }
                else
                {
                    printf(RED "New size (4 bytes) did not copied successfully\n" RESET);
                    return e_failure;
                }

                // copy frame flags 3 byte from input to temp
                if(copy_bytes(3, edInfo) == e_success)
                {
                    printf(GREEN "Image text encoding 1 byte + 2 bytes copied successfully\n" RESET);
                }
                else
                {
                    printf(RED "Image text encoding 1 byte + 2 bytes did not copied successfully\n" RESET);
                    return e_failure;
                }

                // skip mime_length bytes from input file
                // Read old MIME type
                edInfo->old_mime_type = get_old_mime_type(edInfo);
                printf(BLUE "MIME name: %s\n",edInfo->old_mime_type);
                edInfo->old_mime_length = strlen(edInfo->old_mime_type) + 1;
                //printf("%d\n", edInfo->old_mime_length);

                // Write new MIME type
                if(copy_new_data(edInfo->mime_type, edInfo, strlen(edInfo->mime_type)+1) == e_success)
                {
                    printf(GREEN "New mime data copied successfully\n" RESET);
                }
                else
                {
                    printf(RED "New mime data did not copied successfully\n" RESET);
                    return e_failure;
                }

                // Copy picture type byte
                if(copy_bytes(1, edInfo) == e_success)
                {
                    printf(GREEN "1 pic_type bytes copied successfully\n" RESET);
                }
                else
                {
                    printf(RED "1 pic_type bytes did not copied successfully\n" RESET);
                    return e_failure;
                }

                //skip desc_length bytes from input file
                // Read old description
                edInfo->old_desc_type = get_old_mime_type(edInfo);
                printf(BLUE "Desc name: %s\n",edInfo->old_desc_type);
                edInfo->old_desc_length = strlen(edInfo->old_desc_type) + 1;

                //copy description data
                if(copy_new_data(edInfo->old_desc_type, edInfo, edInfo->old_desc_length) == e_success)
                {
                    printf(GREEN "Old desc data copied successfully\n" RESET);
                }
                else
                {
                    printf(RED "Old desc data did not copied successfully\n" RESET);
                    return e_failure;
                }

                //Skip old image bytes
                if(skip_some_bytes(edInfo->l_e_data_size - 1 - edInfo->old_mime_length - 1 - edInfo->old_desc_length, edInfo) == e_success)
                {
                    printf(GREEN "Old image bytes skipped successfully from input file\n" RESET);
                }
                else
                {
                    printf(RED "Old image bytes skipped unsuccessfully from input file\n" RESET);
                    return e_failure;
                }

                // Write new image bytes
                if(copy_new_image_bytes(edInfo) == e_success)
                {
                    printf(GREEN "New actual image data copied successfully\n" RESET);
                }
                else
                {
                    printf(RED "New actual image data did not copied successfully\n" RESET);
                    return e_failure;
                }

                //copy all remainig data and break
                if(copy_remaining_data(edInfo->fptr_ed_mp3_file, edInfo->fptr_temp_file) == e_success)
                {
                    printf(GREEN "All remaining data copied successfully\n" RESET);
                    printf(PPL "Mp3 APIC data edited successfully\n" RESET);

                    fclose(edInfo->fptr_ed_mp3_file);
                    fclose(edInfo->fptr_temp_file);

                    if(edInfo->fptr_mod_image_file)
                        fclose(edInfo->fptr_mod_image_file);

                    // Delete original file
                    if(remove(edInfo->ed_mp3_fname) != 0)
                    {
                        perror("remove");
                        return e_failure;
                    }
                    // Rename temp file
                    if(rename(edInfo->temp_fname, edInfo->ed_mp3_fname) != 0)
                    {
                        perror("rename");
                        return e_failure;
                    }

                    printf("MP3 file updated successfully\n");
                    return e_success;
                }
                else
                {
                    printf(RED "All remaining data did not copied successfully\n" RESET);
                    return e_failure;
                }       
            }
            
            printf(BLUE "Extracted tag is matched with modify tag\n" RESET);
            fseek(edInfo->fptr_ed_mp3_file, -4, SEEK_CUR);
            if(copy_bytes(4, edInfo) == e_success)
            {
                printf(GREEN "Tag 4 bytes copied successfully\n" RESET);
            }
            else
            {
                printf(RED "Tag 4 bytes did not copied successfully\n" RESET);
                return e_failure;
            }

            // Calculate modified text size
            edInfo->l_e_mod_size = (strlen(edInfo->modify_data)+1);
            edInfo->b_e_mod_size = size_convert(sizeof(edInfo->l_e_mod_size), edInfo, edInfo->l_e_mod_size);

            //copy new size
            if(copy_new_size(edInfo) == e_success)
            {
                printf(GREEN "New size (4 bytes) copied successfully\n" RESET);
            }
            else
            {
                printf(RED "New size (4 bytes) did not copied successfully\n" RESET);
                return e_failure;
            }

            printf(PPL "Mp3 tag edited successfully\n" RESET);

            edInfo->b_e_data_size = read_size(4, edInfo);
            edInfo->l_e_data_size = size_convert(sizeof(edInfo->b_e_data_size), edInfo, edInfo->b_e_data_size);
            //copy 3 flag bytes
            if(copy_bytes(3, edInfo) == e_success)
            {
                printf(GREEN "Flag 3 bytes copied successfully\n" RESET);
            }
            else
            {
                printf(RED "Flag 3 bytes did not copied successfully\n" RESET);
                return e_failure;
            }

            // Skip old metadata
            if(skip_some_bytes(edInfo->l_e_data_size-1, edInfo) == e_success)
            {
                printf(GREEN "Old Tag data bytes skipped successfully from input file\n" RESET);
            }
            else
            {
                printf(RED "Old Tag data bytes skipped unsuccessfully from input file\n" RESET);
                return e_failure;
            }

            //copy new data
            if(copy_new_data(edInfo->modify_data, edInfo, edInfo->l_e_mod_size-1) == e_success)
            {
                printf(BLUE "New data copied successfully\n" RESET);
            }
            else
            {
                printf(RED "New data did not copied successfully\n" RESET);
                return e_failure;
            }

            //copy all remainig data and break
            if(copy_remaining_data(edInfo->fptr_ed_mp3_file, edInfo->fptr_temp_file) == e_success)
            {
                printf(GREEN "All remaining data copied successfully\n" RESET);
                printf(PPL "Mp3 tag edited successfully\n" RESET);

                //closing all files
                fclose(edInfo->fptr_ed_mp3_file);
                fclose(edInfo->fptr_temp_file);

                if(edInfo->fptr_mod_image_file)
                    fclose(edInfo->fptr_mod_image_file);

                // Delete original file
                if(remove(edInfo->ed_mp3_fname) != 0)
                {
                    perror("remove");
                    return e_failure;
                }
                // Rename temp file
                if(rename(edInfo->temp_fname, edInfo->ed_mp3_fname) != 0)
                {
                    perror("rename");
                    return e_failure;
                }

                printf("MP3 file updated successfully\n");
                return e_success;
            }
            else
            {
                printf(RED "All remaining data did not copied successfully\n" RESET);
                return e_failure;
            }
            //return e_success;
        }

        else
        {
            printf(BLUE "Extracted tag is not matched with modify tag\n" RESET);
            fseek(edInfo->fptr_ed_mp3_file, -4, SEEK_CUR);
            // write 4 tag bytes as it is 
            if(copy_bytes(4, edInfo) == e_success)
            {
                printf(GREEN "Tag bytes copied successfully\n" RESET);
            }
            else
            {
                printf(RED "Tag bytes did not copied successfully\n" RESET);
                return e_failure;
            }

            // if tag is not matched copy that all tag info
            edInfo->b_e_data_size = read_size(4, edInfo);
            fseek(edInfo->fptr_ed_mp3_file, -4, SEEK_CUR);
            // copy tag size
            if(copy_bytes(7, edInfo) == e_success)
            {
                printf(GREEN "Tag size bytes copied successfully\n" RESET);
            }
            else
            {
                printf(RED "Tag size bytes did not copied successfully\n" RESET);
                return e_failure;
            }

            edInfo->l_e_data_size = size_convert(sizeof(edInfo->b_e_data_size), edInfo, edInfo->b_e_data_size);
            if(copy_bytes(edInfo->l_e_data_size-1, edInfo) == e_success)
            {
                printf(GREEN "Tag data copied successfully\n" RESET);
            }
            else
            {
                printf(RED "Tag data did not copied successfully\n" RESET);
                return e_failure;
            }
        }
    }
    printf("Tag not found\n");
    return e_failure;

}

// Open source and temporary files
Status open_files(EditInfo *edInfo)
{
    edInfo->fptr_ed_mp3_file = fopen(edInfo->ed_mp3_fname, "r");
    if(edInfo->fptr_ed_mp3_file == NULL)
    {
        perror(RED "Error" RESET);
        return e_failure;
    }
    else
        printf(GREEN "mp3 file is opened\n" RESET);

    strcpy(edInfo->temp_fname, "temp.mp3");
    edInfo->fptr_temp_file = fopen(edInfo->temp_fname, "w");
    printf(GREEN "temp file is opened\n" RESET);

    return e_success;
}

// Copy bytes from source to temp file
Status copy_bytes(int size, EditInfo *edInfo)
{
    char *buffer = malloc(size);
    fread(buffer, 1, size, edInfo->fptr_ed_mp3_file);
    fwrite(buffer, 1, size, edInfo->fptr_temp_file);
    free(buffer);
    //printf("%lu\n", ftell(edInfo->fptr_ed_mp3_file));
    return e_success;
}

// Read bytes from source file
char *read_bytes(int size, EditInfo *edInfo)
{
    char *sig = malloc(size+1);
    fread(sig, size, 1, edInfo->fptr_ed_mp3_file);
    sig[size] = '\0';
    //printf("%lu\n", ftell(viInfo->fptr_mp3_file));
    return sig;
}

// Read size value from source file
unsigned int read_size(int size, EditInfo *edInfo)
{
    unsigned int sz;
    fread(&sz, size, 1, edInfo->fptr_ed_mp3_file);
    return sz;
}

// Convert endian format
unsigned int size_convert(int s, EditInfo *edInfo, unsigned int endian_data)
{
    char *ptr = (char *)&endian_data;
    for(int i=0;i<s/2;i++)
    {
        char temp = ptr[i];            //logic to swap
        ptr[i] = ptr[s-1-i];
        ptr[s-1-i] = temp;
    }
    return endian_data;
}

// Write modified size value
Status copy_new_size(EditInfo *edInfo)
{
    unsigned int size = edInfo->b_e_mod_size;
    fwrite(&size, 1, sizeof(size), edInfo->fptr_temp_file);
    return e_success;
}

// Skip unwanted bytes
Status skip_some_bytes(unsigned int size, EditInfo *edInfo)
{
    fseek(edInfo->fptr_ed_mp3_file, size, SEEK_CUR);
    return e_success;
}

// Write modified metadata
Status copy_new_data(char *info, EditInfo *edInfo, unsigned int size)
{
    char *data = info;
    fwrite(data, 1, size, edInfo->fptr_temp_file);
    return e_success;
}

// Copy remaining file content
Status copy_remaining_data(FILE *fptr_src, FILE *fptr_dest)
{
    char ch;
    while(fread(&ch, 1, 1, fptr_src))
    fwrite(&ch, 1, 1, fptr_dest);
    return e_success;
}

// Read old MIME type string
char *get_old_mime_type(EditInfo *edInfo)
{
    static char mime[20];
    int i=0;
    char ch=1;
    while(ch != '\0')
    {
        fread(&ch, 1, 1, edInfo->fptr_ed_mp3_file);
        mime[i++]=ch;
    }
    //printf("%s\n", mime);
    //printf("%lu\n", ftell(edInfo->fptr_ed_mp3_file));
    return mime;
}

// Copy new image data
Status copy_new_image_bytes(EditInfo *edInfo)
{
    int size = edInfo->new_image_size;
    char *buffer = malloc(size);
    fread(buffer, 1, size, edInfo->fptr_mod_image_file);
    fwrite(buffer, 1, size, edInfo->fptr_temp_file);
    free(buffer);
    return e_success;
}