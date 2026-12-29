/*===================================;
 *
 * File: string_manip.h
 * Content: Header file for string 
 * manipulation functions
 * Date: 29/12/2016
 * Author: Andy Oldham
 *
 ************************************/

// c is the address of a hex encoded byte as plain text
// returns the corresponding byte value as an unsinged char
// e.g. if c is the string "1f" the function returns 31.
// c does not have to be null terminated
unsigned char get_byte_from_hex_text(char *c);

