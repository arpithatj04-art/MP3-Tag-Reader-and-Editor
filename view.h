#ifndef VIEW_H
#define VIEW_H

#include "enum.h" // Contains user defined types

/* 
 * Structure to store information required for
 * encoding secret file to source Image
 * Info about output and intermediate data is
 * also stored
 */

#define MAX_SECRET_BUF_SIZE 1
#define MAX_IMAGE_BUF_SIZE (MAX_SECRET_BUF_SIZE * 8)
#define MAX_FILE_SUFFIX 4

typedef struct _ViewInfo
{
    /* Source Image info */
    char *mp3_fname;
    FILE *fptr_mp3_file;
    char *temp;
    unsigned int b_e_content_size;
    unsigned int l_e_content_size;
    char *mime_type;
    int mime_length;

    char image_fname[10];
    FILE *fptr_image_file;

    char *description;
    int description_length;

} ViewInfo;


/* View function prototype */

/* Check operation type */
OperationType check_operation_type(char *argv[]);

/* Read and validate Encode args from argv */
Status read_and_validate_view_args(int, char *argv[], ViewInfo *viInfo);

/* Perform the encoding */
Status enter_view_part(ViewInfo *viInfo);

/* Get File pointers for i/p and o/p files */
Status open_mp3_file(ViewInfo *viInfo);

/* check signature */
char *get_bytes(int size, ViewInfo *viInfo);

/* check version */
unsigned int get_size(int size, ViewInfo *viInfo);

/* Skip bytes */
Status skip_bytes(int size, FILE *fptr_mp3_file);

/* Get MP3 tag information */
Status get_mp3_tag_info(ViewInfo *viInfo);

/* Size conversion from big endian to little endian */
unsigned int size_convertion(int s, ViewInfo *viInfo);

/* Copy matadata bytes */
Status metadata_function(ViewInfo *viInfo);

/* Copy image (APIC) bytes */
Status apic_function(ViewInfo *viInfo);

/* Get MP3 mime type */
char *get_mime_type(ViewInfo *viInfo);

/* Copy image (APIC) bytes */
Status copy_image_bytes(ViewInfo *viInfo);

#endif
