/* pearOS cmds: declarations of the libmd SHA-1 API that Apple's libSystem exports (BSD-2-Clause) */
#ifndef _PEAROS_SHA_H_
#define _PEAROS_SHA_H_
#include <sys/types.h>
#include <CommonCrypto/CommonDigest.h>
typedef CC_SHA1_CTX SHA1_CTX;
__BEGIN_DECLS
void SHA1Init(SHA1_CTX *);
void SHA1Update(SHA1_CTX *, const void *, unsigned int);
void SHA1Final(unsigned char[20], SHA1_CTX *);
char *SHA1End(SHA1_CTX *, char *);
char *SHA1File(const char *, char *);
char *SHA1Data(const void *, unsigned int, char *);
__END_DECLS
#endif
