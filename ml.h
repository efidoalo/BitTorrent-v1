/*========================================;
 *
 * File: ml.h
 * Content: Header file for magnet link
 * processing.
 * Date: 29/12/2026
 * Author: Andy Oldham
 *
 *****************************************/

#include "vector.h"

struct tracker_address
{
	char *hostname; // null terminated hostname string
	char *port; // null terminated udp port string
};

// function that prints a tracker_address structure at tr to 
// standard output
void print_tracker(void *tr);

// returns 1 if ml is btih magnet link format,
//         2 if ml is btmh magnet link format
//         0 if unrecognised format.
unsigned char get_ml_version(char *ml);

// returns a dynamically allocated array of 20 unsigned chars
// which is the SHA1 hash of the info bencoded dictionary.
// version gives the version of ml, 1 for btih, 2 for btmh.
unsigned char *get_info_hash_from_ml(char *ml, int version);

// returns a vector of tracker addresses from the magnet link with
// format given by version. only version values of 1 are supported.
// if an error occurs or an unsupported magnet link version occurs 
// we return 0.
struct vector *get_tracker_addresses_from_ml(char *ml, int version);

