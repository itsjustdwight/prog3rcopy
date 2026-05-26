/* rcopy - client in stop and wait protocol  Written: Hugh Smith */

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/uio.h>
#include <sys/time.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <strings.h>
#include <sys/socket.h> 
#include <netinet/in.h>
#include <netdb.h>

#include "networks.h"
#include "srej.h"

#include "cpe464.h"

typedef enum State STATE;

enum State
{
DONE, FILENAME, RECV_DATA, FILE_OK, START STATE
};

void processFile (char * argv[]);
STATE start_state(char ** argv, Connection * server, uint32_t * clientSeqNum);
STATE filename(char * fname, int32_t buf_size, Connection * server);
STATE recv_data(int32_t output_file, Connection * server, uint32_t * clientSeqNum);
STATE file_ok(int * outputFiled, char *outputFileName);
void check_args(int arg, char ** argv); 

int main (int argc, char *argv[])
{

    check_args(argc, argv);

    sendtoErr_init(atof(argv[4]), DROP_ON, FLIP_ON, DEBUG_ON, RSEED_ON);

    processFile(argv);

    return 0;
}

void processFile(char * argv[])
{
    // argv needed to get file names, server name and server port number
    Connection * server = (Connection *) calloc (1, sizeof (Connection)):
    uint32_t clientSeqNum = 0;
    int32_t output_file_fd = 0;
    STATE state = START_STATE;

    while (state != DONE)
(
switch (state)
case START_STATE:
state - start_state (argy, server, clientSegNum) ; break;
case FILENAME:
state • filename (argv[1], atol (argv[3]), server) : break;
case FILE_OK:
state • file_ok(foutput_tile_fd, argv[21);
break;
case RECV_ DATA:
state • recv_data (output_ file_fd, server, sclientSeqium) : break;
case DONE:
break:
desanlt：
printf ("ERROR - in default stateln"); break;
)
STATE start_state(char ** argv, Connection * server, uint32_t * clientSeqNum)
// Returns FILENAME if no error, otherwise DONE (to many connects, cannot connect to
sever) uint 8
_t packet [MAX_LEN] :
uint8_t buf [MAX_LEN);
int fileNamelen = strlen(argv[1]):
STATE returnValue • FILENAME:
wint32_t buffersize - 0:
I1 if we have connected to server before, close it before reconnect
(server->sk_num > 0)
(
close (server->sk_num) :
)
11 (udpClientSetup(argv[5], atoi(argv[6]), server) < 0)
(
could not connect to server returnValue • DONE;
)
else
(
//Il put in buffer size (for sending data) and filename
bufferSize = htonl(atoi (argv[31));
memcpy (buf, sbuffersize, SIZE_OF_BUF_SIZE) ;
memcpy (&buf[SIZE_OF_BUE_SIZE), fileNameLen) fileNameLen):
printIPv6Info(&server->remote) ;
send buf (buf, fileNamelen + SIZE_OF_BUF_SIZE, server, FNAME, *clientSeqNum, packet);
(*clientSegNum) ++;
returnValue • FILENAME;
)
return returnValue;
)
STATE filename (char * fname, int32_t buf_size, Connection * server
(
// 11 Send the file name, get response
/ return START_STATE 1f no reply from server, DONE if bad filename, FILE_OK
otherwise
int returnValue - START_STATE:
_t packet [MAX_LEN] :
uint8
t flag = 0;
uint32_t seq_num = 0;
int32_t reev_check • 0; static int retryCount • 0;
if ((returnValue processSelect (server, retryCount, START_STATE, FILE_OK, DONE)) -
FILE_OK)
(
recy_check • recy_buf (packet, MAX_LEN, server->sk_num, server, aflag, aseg_num);
/* check for bit flip */ it (recv_check CRC_ERROR)
returnValue • START_STATE;
else if (flag = ENAME_BAD)
printf ("File is not found\n", fname) ; returnValue • DONE;
)
else
if (flag • DATA)
-
// file yes/no packet lost - instead its a data packet
returnValue - FILE_OK:
)
return (returnValue):
STATE file_ok(int * outputfilerd, char*outputfileliane)
STATE returnValue • DONE:
if ((*outputF11eFd - open (output FileName, O_CREAT | _TRUNC | O_WRONLY, 0600)) < 0)
perror ("File open error: "); returnValue • DONE;
 else (
returnValue • RECV_DATA;
)
return returnValue;
)
STATE recy_data(int32_t output_file, Connection * server, uint32_t * clientSeqfum)
uint32_t seq num = 0;
uint32.
_* acksegium • 07
uint8 t flag • 07
int32_t data_len = 0;
uinti_t data_but (MAX_LEN);
uint®_t packet [MAX_LEN) ;
static int32
_t expected_seg_num • START_SEQ_NUM;
if (select_call (server->sk_num, LONG_TIME, 0) = 0)
printf ("Timeout after 10 seconds, server must be gone. \n"); return DONE:
)
data_len - recv_buf (data_buf, MAX_LEN, server->sk_num, server, sflag, sseqnum) :
/* do state RECV_DATA again if there is a crc error (don't send ack, don't write data) */
1f (data_len - CRC_ERROR)
return RECV_DATA;
if (flag = END_OF_FILE)
(
/* send ACK */
send buf (packet, 1, server, EOF_ACK, *clientSegNum, packet) ;
(*clientSegNum) ++; printf ("File done\n");
return DONE:
)
else
(
/* send ACK */
ackSegNum = htonl (seq_num) ;
send_buf ( (uint8_t *) sackSeqNum, sizeof (ackSegNum), server, ACK, *clientSeqNum, packet) :
(*clientSegNum) ++;
if (seq_num = expected_seq_num)
(
expected_seq_num++;
write (output_file, adata_buf, data_len) :
return RECV_DATA;
)
void check_args (int argo, char **argv)
 （argc ！=7）
(
1): exit (-1);
printf ("Usage $s fromFile toFlle buffer_size error_rate hostname port\n", argvio
}
if (strlen (argv[1]) > 1000).
printf ("FROM filename to long needs to be less than 1000 and 1s: 1d\n", stelen( argv(1])) :
exit (-1);
if (
(strlen (argv[2]) > 1000)
printf ("TO filename to long needs to be less than 1000 and is: 1d\n", strlen( argv(11)) ;
exit (-1) ;
)
if (atoi (argv[3]) < 400 || atoi (argv[3]) > 1400)
(
1f
printf("Buffer size needs to be between 400 and 1400 and is: Sd\n", atol(argv|3
1)) :
exit (-1):
(atol (argv[4]) < 0 11 atoi (argv[4]) > 1 )
printe("Error rate needs to be between 0 and less then 1 and 19: Sd\a", atol(argv
(41)) ;
exit (-1);

