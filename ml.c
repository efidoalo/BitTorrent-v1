/*=================================;
 *
 * File: ml.c
 * Content: Magnet link processing
 * source file.
 * Date: 29/12/2026
 * Author: Andy Oldham
 *
 ***********************************/

#include "string_manip.h"
#include "ml.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <errno.h>

void print_tracker(void *tr)
{
	struct tracker_address *t = (struct tracker_address *)tr;
	printf("{%s:%s}", t->hostname, t->port);
}

// ml is a null terminated magnet link string.
// returns 1 for btih version of magnet link,
// returns 2 for btmh version of magnet link,
// otherwise returns 0 for unrecognized format of magnet link
unsigned char get_ml_version(char *ml)
{
	char *v1_prefix = "magnet:?xt=urn:btih:";
	size_t v1_prefix_len = strlen(v1_prefix);
	char *v2_prefix = "magnet:?xt=urn:btmh:";
	size_t v2_prefix_len = strlen(v2_prefix);
	if (strncmp(ml, v1_prefix, v1_prefix_len) == 0) {
		return 1;
	}
	else if (strncmp(ml, v2_prefix, v2_prefix_len)==0) {
		return 2;
	}
	else {
		return 0;
	}
}


// returns the 20 byte sha1 hash of the bencoded info dictionary contained
// within the magnet link ml. version gives the ml version, 1 for btih and 
// 2 for btmh
// 
// returns 0 on error or unsupported ml version
unsigned char *get_info_hash_from_ml(char *ml, int version)
{
	if (version != 1) {
		return 0;
	}
	char *v1_prefix = "magnet:?xt=urn:btih:";
	size_t v1_prefix_len = strlen(v1_prefix);
	unsigned char *info_hash = (unsigned char *)malloc(20);
	if (info_hash == NULL) {
		printf("Error allocating memory to store sha1 info hash. %s.\n",
			strerror(errno));
		return 0;
	}
	for (int i=0; i<20; ++i) {
		info_hash[i] = get_byte_from_hex_text(&(ml[v1_prefix_len+(i*2)]));
	}
	return info_hash;
}

// returns a hostname which starts at ml.
// returns 0 if no hostname exists or is in unsupported format
char *get_hostname(char *ml)
{
	char *tracker_address_label = "&tr=";
	char *tracker_address_prefix = "udp%3A%2F%2F";
	char *port_prefix = "%3A";
	size_t tracker_address_prefix_len = strlen(tracker_address_prefix);
	size_t ml_strlen = strlen(ml);
	if (ml_strlen <= tracker_address_prefix_len) {
		return 0;
	}
	int index = tracker_address_prefix_len;
	int end_index = index;
	while (end_index < (ml_strlen-3)) {
		if (strncmp(&(ml[end_index]), port_prefix, 3) == 0) {
			--end_index;
			break;
		}
		else if (strncmp(&(ml[end_index]), tracker_address_label, 4)==0) {
			return 0; // no udp port specified for hostname
		}
		++end_index;
	}
	if (end_index >= (ml_strlen-3)) {
		return 0; // no associated port number found
	}
	char *hostname = (char *)malloc(end_index-index+2);
	if (hostname == NULL) {
		printf("Error allocating memory for tracker udp hostname. %s.\n",
			strerror(errno));
		return 0;
	}
	hostname[end_index-index+1]=0;
	memcpy(hostname, &(ml[index]), end_index-index+1);
	return hostname;
}

// ml is the address of a udp port number as decimal text. We return the decimal
// udp port number as a null terminated string. ml does not necessarily 
// terminate after the port number. returns 0 on error or if port isnt present
char *get_port(char *ml)
{
	char *tracker_address_label = "&tr=";
        char *forward_slash_prefix = "%2F";
	size_t ml_strlen = strlen(ml);
	if (ml_strlen == 0) {
		return 0;
	}
	int end_index = 0;
	for (int i = 0; i < ml_strlen; ++i) {
		if (i < (ml_strlen-3)) {
			if (strncmp(&(ml[i]), tracker_address_label, 4) == 0) {
				end_index = i-1;
				break;
			}
		}
		if ( i< (ml_strlen-2)) {	
			if (strncmp(&(ml[i]), forward_slash_prefix, 3)==0) {
				end_index = i-1;
				break;
			}
		}
		if ( i == (ml_strlen-1)) {
			end_index = ml_strlen-1;
		}
	}	
	char *port = (char *)malloc(end_index + 2);
	if (port == 0) {
		printf("Error allocating memory for udp tracker port number. %s.\n", strerror(errno));
		return 0;
	}
	port[end_index+1] = 0;
	memcpy(port, ml, end_index+1);
	return port;
}

struct vector *get_tracker_addresses_from_ml(char *ml, int version)
{
	if (version != 1) {
		return 0;
	}
	struct vector *trackers = vector_null_init(sizeof(struct tracker_address), 
						   print_tracker);
	char *tracker_address_label = "&tr=";
	char *tracker_address_prefix = "udp%3A%2F%2F";
	char *port_prefix = "%3A";
	size_t ml_strlen = strlen(ml);
	size_t tracker_address_prefix_len = strlen(tracker_address_prefix);
	for (int i=0; i<(ml_strlen-4); ++i) {
		if (strncmp(&(ml[i]), tracker_address_label, 4)==0) {
			char *hostname = 0;
			char *port = 0;
			if (i<(ml_strlen-tracker_address_prefix_len)) {
				if (strncmp(&(ml[i+4]), tracker_address_prefix,
					    tracker_address_prefix_len)==0) {
					hostname = get_hostname(&(ml[i+4]));
					if (hostname == 0) {
						continue;
					}
					else {
						i += (strlen(hostname) + 4 + tracker_address_prefix_len);
						if (i < (ml_strlen-3)) {
							if (strncmp(&(ml[i]), 
								    port_prefix, 
								    3) == 0) {
								port = get_port(&(ml[i+3]));
								if (port == 0) {
									continue;
								}	
							}
						}
					}
				}
			}
			if ((hostname != 0) && (port != 0)) {
				struct tracker_address ta;
				ta.hostname = hostname;
				ta.port = port;
				vector_push_back(trackers, &ta);

			}

		}
	}
	return trackers;
}
