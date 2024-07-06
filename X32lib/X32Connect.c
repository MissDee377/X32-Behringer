/*
 * X32Connect.c
 *
 *  Created on: Aug 6, 2016
 *      Author: Patrick-Gilles Maillot
 *
 *
 *  interface:
 *    int X32connect(int Xconnected, char* Xip_str, int btime)
 *    Xconnected	0 if not already connected, 1 if connected
 *    Xip_str		the X32 IP address as a string (e.g. "192.168.1.64")
 *    btime			the final timeout value after connection
 *
 *    returns 1 if connection to X32 is successful
 *            0 if the connection to X32 could not be established
 *
 */
#ifdef __WIN32__
#include <winsock2.h>
#else
#include <sys/socket.h>
#include <sys/param.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <fcntl.h>
#endif
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <string.h>



#define BSIZE		64		// communication buffer size

#define RPOLL													\
	do {														\
		FD_ZERO (&ufd);										\
		FD_SET (Xfd, &ufd);									\
		p_status = select(Xfd+1, &ufd, NULL, NULL, &timeout);	\
	} while (0);
//
#define RECV											\
do {													\
	r_len = recvfrom(Xfd, buf, BSIZE, 0, 0, 0);			\
} while (0);
//
#define SEND(b, l)											\
do {														\
	if (sendto (Xfd, b, l, 0, Xip_addr, Xip_len) < 0) {		\
		perror ("Error while sending data");				\
		exit (EXIT_FAILURE);								\
	}														\
} while(0);

extern int 			Xsprint(char *bd, int index, char format, void *bs);

// external references
//
extern int					Xfd;				// our socket
extern struct sockaddr_in	Xip;
extern struct sockaddr*		Xip_addr;

extern fd_set 				ufd;
extern int					p_status;

#ifdef __WIN32__
extern WSADATA 				wsa;
extern int					Xip_len;	// length of addresses
#else
extern socklen_t			Xip_len;	// length of addresses
#endif
//
int X32Connect(int Xconnected, char* Xip_str, char* Xport_Str, int btime) {
	char				buf[BSIZE];
	int					len;
	struct timeval		timeout;

//
	if (Xconnected) {
		close (Xfd);
		return 0;
	} else {
//
// initialize communication with X32 server at IP ip and PORT port
#ifdef __WIN32__
//Initialize winsock
		if (WSAStartup(MAKEWORD(2,2),&wsa) != 0) {
			perror("WSA Startup Error");
			exit(EXIT_FAILURE);
		}
#endif
		// Create the UDP socket
		if ((Xfd = socket(PF_INET, SOCK_DGRAM, IPPROTO_UDP)) < 0) {
			perror("X32 socket creation error");
			return 0; // Make sure we don't considered being connected
		} else {
			// Construct the server sockaddr_in structure
			memset(&Xip, 0, sizeof(Xip));				// Clear struct
			Xip.sin_family = AF_INET;					// Internet/IP
			Xip.sin_addr.s_addr = inet_addr(Xip_str);	// IP address
			Xip.sin_port = htons(atoi(Xport_Str));		// server port "10023"
			// Non blocking mode
			timeout.tv_sec = 0;
			timeout.tv_usec = 100000; //Set timeout for non blocking recvfrom(): 100ms
			//
			len = Xsprint(buf, 0, 's', "/info");
			SEND(buf, len)
			RPOLL		// poll for data in
			if (p_status < 0) {
				perror("Polling for data failed");
				return 0; // Make sure we don't considered being connected
			} else if (p_status > 0) {
			// We have received data - process it!
				len = recvfrom(Xfd, buf, BSIZE, 0, 0, 0); //(struct sockaddr *)&Xip, &Xip_len);
				if (strcmp(buf, "/info") != 0) {
					perror ("Unexpected answer from X32");
					return 0;
				}
			} else {
			// time out... Not connected or Not an X32
				perror("X32 reception timeout");
					return 0; // Make sure we don't considered being connected
			}
		}
	}
	timeout.tv_usec = btime; //Set timeout for non blocking recvfrom(): 5ms
	return 1; // We are connected !
}

// DAB added X32Send(), and X32Recv() to this module
// Formerly defined in the standalone X32UDP module
int X32Send(char *buffer, int lentgh) {
//
// Sends data to X32 server at IP and PORT previously set
// with X32Connect()
//
// Input: String - Pointer to data buffer to send
// Input: integer - Length of data in bytes
//
// Returns int:
//   -1 : Error on Sending data
// >= 0 : Actual length of data sent, no error
//
// Just send data
	return (sendto (Xfd, buffer, lentgh, 0, Xip_addr, Xip_len));
}


int X32Recv(char *buffer, int time_out) {
//
// Receives data from X32 server
//
// Input: String - Pointer to buffer to save data to,
//                 should be capable of receiving 512 bytes
// Input: integer - time_out (in us) for receiving data:
//					depending on systems capabilities, positive and non-zero
//					values may also result in no data (start with a value of 10ms)
//
// Returns int:
// -1 : Error on reading data
//  0 : No error, timeout reached or no data
// >0 : data length in the buffer
//
	struct timeval		timeout;

	timeout.tv_sec = 0;
	timeout.tv_usec = time_out; //Set timeout for non blocking recvfrom()
	FD_ZERO (&ufd);
	FD_SET (Xfd, &ufd);							// X32 sent something?
	if ((p_status = select(Xfd+1, &ufd, NULL, NULL, &timeout)) > 0) {
		return recvfrom(Xfd, buffer, BSIZE, 0, 0, 0); // return length
	} else if (p_status < 0) {
		return -1; //An error occurred on polling
	}
	return 0; // No error, timeout
}
