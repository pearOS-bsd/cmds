/* pearOS cmds: declarations of the libmd MD5 API that Apple's libSystem exports (BSD-2-Clause) */
#ifndef _PEAROS_MD5_H_
#define _PEAROS_MD5_H_
#include <sys/types.h>
#include <CommonCrypto/CommonDigest.h>
typedef CC_MD5_CTX MD5_CTX;
#define MD5_DIGEST_LENGTH 16
__BEGIN_DECLS
void MD5Init(MD5_CTX *);
void MD5Update(MD5_CTX *, const void *, unsigned int);
void MD5Final(unsigned char[16], MD5_CTX *);
char *MD5End(MD5_CTX *, char *);
char *MD5File(const char *, char *);
char *MD5FileChunk(const char *, char *, off_t, off_t);
char *MD5Data(const void *, unsigned int, char *);
__END_DECLS
#endif
#define MD5Init CC_MD5_Init
#define MD5Update CC_MD5_Update
#define MD5Final CC_MD5_Final
