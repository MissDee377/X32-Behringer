/*
 * X32UDP.c
 *	(POSIX compliant version, Linux... (Windows too))
 *  Created on: June 2, 2015
 *      Author: Patrick-Gilles Maillot
 *
 *      Copyright 2015, Patrick-Gilles Maillot
 *      This software is distributed under he GNU GENERAL PUBLIC LICENSE.
 *
 *      This software allows connecting to a remote X32 or XAIR system using
 *      UDP protocol; It provides a set of connect, send and receive functions.
 *      The receive mode is non-blocking, i.e. a timeout enables returning from
 *      the call even if no response is obtained by the server.
 *
 *      Send and Receive buffers are provided by the caller. No provision is
 *      made in this package to keep or buffer data for deferred action or
 *      transfers.
 *
 *      Note: This package was updated to use select() timeouts rather than
 *      calls to poll() to handle non-blocking IO.
 */

#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <unistd.h>
#include "X32Lib/libX32.h"

#define BSIZE	512		// MAX receive buffer size
//
#ifdef __WIN32__
#include <winsock2.h>
#else
#include <sys/socket.h>
#include <arpa/inet.h>
#endif
//


//
// Test purpose only - comment when linking the package to an application
//
#include <stdio.h>
int main() {

	char 	r_buf[BSIZE];
	char	s_buf[] = {"/status\0"};
	int		r_len = 0;
	int		s_len = 0;
	int		ten_mills = 10000;
	int		status;

	// X32Connect sends an "/info" command to test the socket
	status = X32Connect(0, "10.0.0.54", "10023", 20000);
	printf ("Connection status: %d\n", status);

	if (status == 1) {
		// Send a /status command to further verify talking to an X32
		s_len = X32Send(s_buf, 8);
		printf ("Send status: %d\n", s_len);
		if (s_len) {
			r_len = X32Recv(r_buf, ten_mills);
			printf ("Recv status: %d\n", r_len);
			s_len = 0;
			while (r_len--) {
				if (r_buf[s_len] < ' ') putchar('~');
				else putchar(r_buf[s_len]);
				s_len++;
			}
			putchar('\n');
		}
	}
	return 0;
}
