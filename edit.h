#ifndef EDIT_H
#define EDIT_H

#include "enum.h" // Contains user defined types

/* 
 * Structure to store information required for
 */

typedef struct _EditInfo
{
    char modify_tag[5];
    char *modify_data;

    char *ed_mp3_fname;
    FILE *fptr_ed_mp3_file;
    
    char temp_fname[9];
    FILE *fptr_temp_file;

    //APIC
    char *mod_image_fname;
    FILE *fptr_mod_image_file;
    char mime_type[11];
    unsigned long l_e_image_size;
    unsigned long b_e_image_size;
    char *old_mime_type;
    int old_mime_length;
    unsigned long new_image_size;
    char *old_desc_type;
    int old_desc_length;

    
    unsigned int b_e_data_size;
    unsigned int l_e_data_size;

    unsigned int l_e_mod_size;
    unsigned int b_e_mod_size;


} EditInfo;


/* Edit function prototype */

/* Read and validate Decode args from argv */
Status read_and_validate_edit_args(int, char *argv[], EditInfo *edInfo);

/* Perform the decoding */
Status do_edit(EditInfo *edInfo);

/* Get File pointers for i/p and o/p files */
Status open_files(EditInfo *edInfo);

/* Copy bytes from input to temp mp3 file */
Status copy_bytes(int size, EditInfo *edInfo);

/* Read bytes from mp3 file */
char *read_bytes(int size, EditInfo *edInfo);

/* Read size from mp3 file */
unsigned int read_size(int size, EditInfo *edInfo);

/* Size conversion from one endian to other endian */
unsigned int size_convert(int s, EditInfo *edInfo, unsigned int endian_data);

/* Copy new size to temp file */
Status copy_new_size(EditInfo *edInfo);

/* Skip data bytes from input file */
Status skip_some_bytes(unsigned int size, EditInfo *edInfo);

/* Copy new data to temp file */
Status copy_new_data(char *info, EditInfo *edInfo, unsigned int size);

/* Copy all remaining data to temp file */
Status copy_remaining_data(FILE *fptr_src, FILE *fptr_dest);

/* To get old mime type */
char *get_old_mime_type(EditInfo *edInfo);

/* To copy actual image data */
Status copy_new_image_bytes(EditInfo *edInfo);

#endif
