/*================================;
 *
 * File: string_manip.c
 * Content: Source file defining
 * string manipulation functions.
 * Date: 29/12/2026
 * Author: Andy Oldham
 *
 ********************************/

// returns the unsigned char byte value corresponding to the
// hex text string given at address c. c doesnt have to be null terminated, but
// must contain two characters from a-f and 0-9 (this is not checked)
unsigned char get_byte_from_hex_text(char *c)
{
        unsigned char byte = 0;
        if ((*c) >= 97) {
                byte += ((*c) - 87)*16;
        }
        else if ( (*c) >= 65) {
                byte += ((*c) - 55)*16;
        }
        else if ( (*c) >= 48) {
                byte += ( (*c) - 48)*16;
        }
        ++c;
        if ((*c) >= 97) {
                byte += (*c) - 87;
        }
        else if ( (*c) >= 65) {
                byte += (*c) - 55;
        }
        else if ( (*c) >= 48) {
                byte +=  (*c) - 48;
        }
        return byte;
}

