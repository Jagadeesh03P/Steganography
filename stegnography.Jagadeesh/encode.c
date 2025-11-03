#include <stdio.h>
#include "encode.h"
#include "types.h"
#include<string.h>
#include "common.h"
/* Function Definitions */

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */
uint get_image_size_for_bmp(FILE *fptr_image)//get the image size for bmp
{
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);
    printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    printf("height = %u\n", height);
    fseek(fptr_image, 54, SEEK_SET); // Reset after reading size


    // Return image capacity
    return width * height * 3;
}
uint get_file_size(FILE *fptr)//get file size
{
    uint current_pos=ftell(fptr);//get current file position
    fseek(fptr,0,SEEK_END);//move the file pointer to end of the file
    uint size=ftell(fptr);//get file size
    fseek(fptr,current_pos,SEEK_SET);//reset file position
    return size;
}
/* 
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */
Status open_files(EncodeInfo *encInfo)
{
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "rb");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)//check for file open
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

    	return e_failure;
    }

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "rb");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

    	return e_failure;
    }
    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "wb");
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

    	return e_failure;
    }
    return e_success;
}
OperationType check_operation_type(char *argv[])
{
    if (strcmp(argv[1], "-e") == 0) //check for encoding operation
    {
        return  e_encode;
    }
    else if(strcmp(argv[1],"-d")==0)//check for decoding operation
    {
        return e_decode;
    }
    else
    {
        return e_unsupported;
    }
}
Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)//validate argc arguments
{
    if(strstr(argv[2],".bmp")!=NULL)//validate source image file
    {
        encInfo->src_image_fname = argv[2];
    }
    else
    {
        printf("Error:It is not a bmp file\n");
        return e_failure;
    }
    if(strstr(argv[3],".txt")!=NULL)//validate secret image file
    {
        encInfo->secret_fname = argv[3];
    }
    else
    {
        printf("error:It is not a .txt file\n");
        return e_failure;
    }
    if(argv[4]!=NULL)//validate destination image file
    {
        if(strstr(argv[4],".bmp")!=NULL)
        {
            encInfo->stego_image_fname = argv[4];
        }
        else
        {
             encInfo->stego_image_fname = "stego_img.bmp";   
        }
    }
    else
    {
        encInfo->stego_image_fname = "stego_img.bmp";
    }
    return e_success;
}
Status check_capacity(EncodeInfo *encInfo)
{
    encInfo->image_capacity=get_image_size_for_bmp(encInfo->fptr_src_image);//calculate the image capicity
    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);//calculate secret file size
    int required_file_size; 
    required_file_size = ((strlen(MAGIC_STRING)+MAX_FILE_SUFFIX + sizeof(int)+ encInfo->size_secret_file)*8);//calculate requireed file size
    if (encInfo->image_capacity > required_file_size)//check if capacity is sufficient or not
        return e_success;
    else
        return e_failure;
}
Status copy_bmp_header(FILE *fptr_src_image, FILE *fptr_dest_image)
{
    char header[54];//buffer to store the header
    fseek(fptr_src_image,0,SEEK_SET);
    fread(header,54,1,fptr_src_image);//read bmp header from source
    fwrite(header,54,1,fptr_dest_image);//write bmp header to destination 
    printf("Header copied successfully\n");
    return e_success;
}
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)//encode magic string
{
    int magic_string_len=strlen(magic_string);//calcute the length of magic string
    encode_data_to_image((char *)magic_string,magic_string_len,encInfo->fptr_src_image,encInfo->fptr_stego_image);
    printf("Magic string encoded successfully\n");
    return e_success; // Magic string encoded successfully
}
Status encode_data_to_image(char *data, int size,FILE *fptr_src_image,FILE *fptr_stego_image)//encode data to image
{
    //int size= strlen(magic_string)
    unsigned char rgb[8];//create buffer to store the 8 bytes
    for (int i = 0; i <size ; i++) 
    {
        fread(rgb,8,1,fptr_src_image);//read 8 bytes from source image
        encode_byte_to_lsb(data[i],(char*) rgb);
        fwrite(rgb,8,1,fptr_stego_image);//write encoded buffer to stego image
    }
   
    return e_success;
}
Status encode_byte_to_lsb( char byte, char *buffer) //encode a byte into lsb of buffer
{
    for (int i = 0; i <8; i++) //loop through each byte
    {
        unsigned char bit = (byte >> (7-i)) & 1;//extract each bit of the byte
        buffer[i]=(buffer[i]&~1)|bit;//replace lsb bit from byte
    }
    return e_success; // Byte encoded successfully
}
Status encode_size_to_lsb(int size,FILE *fptr_src_image,FILE *fptr_stego_image)//encode size into least
{
    int i;
    unsigned char buffer[32];//buffer to store 32 bytes
    fread(buffer,32,1,fptr_src_image);//read 32 bytes from source image
    for( i=0;i<32;i++)//loop through each bit of the size
    {
        unsigned char bit = (size>> (31-i)) & 1;//Extract current bit of the size
        buffer[i]=(buffer[i]&~1)|bit;//replace lsb with extracted bit
    }   
    //printf("%d\n",buffer[i]);
    fwrite(buffer,32,1,fptr_stego_image);//Write encoded buffer into stego image
    return e_success;
}
Status encode_secret_file_extn_size(long int size,EncodeInfo *encInfo)//function to encode secret file extension
{
    if( encode_size_to_lsb(size,encInfo->fptr_src_image,encInfo->fptr_stego_image)!=e_success)//encode size in to image
    {
        return e_failure;
    }
    return e_success;
}





Status encode_secret_file_extn(const char *file_extn, EncodeInfo *encInfo)//encode secret file extension
{
if( encode_data_to_image((char*)file_extn,strlen(file_extn),encInfo->fptr_src_image,  encInfo->fptr_stego_image)!=e_success)//encode file extension in to image
{
    return e_failure;
}
    return e_success;
}
Status encode_secret_file_size(long file_size,EncodeInfo *encInfo)//encode secret file size
{
   if(encode_size_to_lsb(file_size,encInfo->fptr_src_image, encInfo->fptr_stego_image)!=e_success)//encode file size in to image
   {
    return e_failure;
   }
   return e_success;
}



Status encode_secret_file_data(EncodeInfo *encInfo)//encode Secret file data
{
    fseek(encInfo->fptr_secret, 0, SEEK_SET);//reset file pointer to beginning of the file
    char ch;
    while ((ch = fgetc(encInfo->fptr_secret)) != EOF)//loop through each byte of secret file
    {
        if (encode_data_to_image(&ch, 1, encInfo->fptr_src_image, encInfo->fptr_stego_image) != e_success)//encode data in to image
        {
            printf("Error: Failed to encode secret data byte\n");
            return e_failure;
        }
    }
    return e_success;
}


Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)//copy remaining image data int to image
{
    char ch;
    while ((fread(&ch, 1, 1, fptr_src))==e_failure)//read remaining image data from source image
    {
        fwrite(&ch, 1, 1, fptr_dest);//copy remaining data into 
    }
    return e_success;
}



Status do_encoding(EncodeInfo *encInfo) 
{
    // Step 1: Check capacity
    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);
    if (check_capacity(encInfo) != e_success) 
    {
        printf("ERROR: Insufficient image capacity.\n");
        return e_failure;
    }
    printf("Capacity is sufficient.\n");

    // Step 2: Copy header
    if (copy_bmp_header(encInfo->fptr_src_image, encInfo->fptr_stego_image) != e_success)
     {
        printf("ERROR: Failed to copy BMP header.\n");
        return e_failure;
    }
   // printf("Copied header successfully.\n");

    //  Encode magic string
    if (encode_magic_string(MAGIC_STRING, encInfo) != e_success) 
    {
        printf("ERROR: Failed to encode magic string.\n");
        return e_failure;
    }

    // Encode secret file extension size and extension
    const char *file_extn = ".txt"; // You can extract from filename instead
    long extn_size = strlen(file_extn);
    if (encode_secret_file_extn_size(extn_size, encInfo) != e_success) 
    {
        printf("ERROR: Failed to encode file extension size.\n");
        return e_failure;
    }
    if (encode_secret_file_extn(file_extn, encInfo) != e_success) 
    {
        printf("ERROR: Failed to encode file extension.\n");
        return e_failure;
    }

    //  Encode size of secret file
    if (encode_secret_file_size(encInfo->size_secret_file, encInfo) != e_success)
     {
        printf("ERROR: Failed to encode secret file size.\n");
        return e_failure;
    }

    //  Encode secret file data
    if (encode_secret_file_data(encInfo) != e_success) 
    {
        printf("ERROR: Failed to encode secret file data.\n");
        return e_failure;
    }
    //  Copy remaining image data
    if (copy_remaining_img_data(encInfo->fptr_src_image, encInfo->fptr_stego_image) != e_success)
     {
        printf("ERROR: Failed to copy remaining image data.\n");
        return e_failure;
    }
    //printf("Encoding completed successfully.\n");
    return e_success;
}
