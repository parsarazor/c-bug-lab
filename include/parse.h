#ifndef CBL_PARSE_H
#define CBL_PARSE_H

/* Parses a TCP port. Returns 1..65535 for a valid decimal port, or -1 for anything else. */
int parse_port(const char *s);

#endif
