/* libmd API of SHA384 as Apple's libSystem exports it; the SDK has no header. BSD-2-Clause. */
#ifndef _PEAROS_SHA384_H_
#define _PEAROS_SHA384_H_
#include <sys/types.h>
#include <CommonCrypto/CommonDigest.h>
typedef CC_SHA512_CTX SHA384_CTX;
__BEGIN_DECLS
void SHA384_Init(SHA384_CTX *);
void SHA384_Update(SHA384_CTX *, const void *, size_t);
void SHA384_Final(unsigned char *, SHA384_CTX *);
char *SHA384_End(SHA384_CTX *, char *);
char *SHA384_Data(const void *, unsigned int, char *);
char *SHA384_File(const char *, char *);
char *SHA384_FileChunk(const char *, char *, off_t, off_t);
__END_DECLS
#endif
