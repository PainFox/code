#include <stdio.h>
int main()
{
    unsigned char poly = 0x07;
    unsigned char crc = 0x00;

    crc = 0x13;

    for(int i = 0; i < 8; i++)
    {
        unsigned char msb = (crc >> 7) & 0x01;
        crc <<= 1;
            if(msb)
        {
            crc ^= poly;
        }
    }

    printf("%x", crc);
    return 0;
}

