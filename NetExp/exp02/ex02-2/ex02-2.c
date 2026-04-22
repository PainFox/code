#include <stdio.h>
#include <string.h>

int hex_string_to_bytes(const char *hex, unsigned char *bytes)
{
    int count = 0;
    char *token;
    char *copy = strdup(hex);   // strdup是堆操作，注意内存释放
    token = strtok(copy, " ");

    while (token != NULL)
    {
        // printf("%s\n", token);
        bytes[count++] = token;
        token = strtok(NULL, " ");  // 传入NULL继续先前操作
    }
    
    free(copy);
    return count;
}

unsigned char crc8_stream(const char *data, int len)
{
    unsigned char crc = 0x00;
    for(int i = 0; i < len; i++)
    {
        crc = crc8_update(crc, data[i]);
    }
}

unsigned char crc8_update(unsigned char crc, unsigned char data)
{
    uint8_t poly = 0x07;
    for(int i =0; i < 8; i++)
    {
        
    }
    
}




int main()
{
    char input[256];
    unsigned char data[128];
    int len;
    
    printf("随便写点");

    fgets(input,sizeof(input),stdin);
    input[strcspn(input,"\n")] = '\0';  // 注意'\0'代表字符串结束

    len = hex_string_to_bytes(input, data);
    if(len <= 0)
    {
        printf("wrong input");
        return 1;
    }


    
    return 0;
}