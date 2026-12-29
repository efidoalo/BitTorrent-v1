/*=======================================;
 *
 * File: bt.c
 * Cotnent: A minimal BitTorrent program
 * for downloading (and uploading) files.
 * Date: 28/12/2026
 * Author: Andy Oldham
 *  
 *  Compile with gcc -I ~/Documents/C-containers -c bt.c
 *  Link with gcc bt.o -o bt ~/Documents/C-containers/vector.o ml.o string_manip.o
 *  Execute with a single arguement, the magnet link.
 *
 ***************************************/

#include "ml.h"
#include "vector.h"
#include <stdio.h>

int main(int argc, char *argv[])
{
	if (argc == 1) {
		printf("Error, expected magnet link as the only command line argument.\n");
		return 0;
	}
	char *ml = argv[1];
	int ml_version = get_ml_version(ml);
	struct vector *tracker_addresses = get_tracker_addresses_from_ml(ml, ml_version);
	vector_print(tracker_addresses);
}	
