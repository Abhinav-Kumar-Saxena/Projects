#ifndef VIEW_H
#define VIEW_H



int validate_view(char *file);
int view_data(char *file);
unsigned int BtoL_endian(unsigned char *size_of_tag);

void convert_tag(char *tag, char *arr);
void edit_mp3(char *tag, char *new, char *filename); 
void copy_header(FILE *fptr, FILE *temp);   
int big_to_little(FILE *fp, unsigned char *size);
unsigned char e_encoding(FILE *fptr);
void e_read_content(FILE *fp, char *data, int size);
void little_to_big(int value, unsigned char *size);
void copy_ramaining(FILE *fp, FILE *temp);


#endif

