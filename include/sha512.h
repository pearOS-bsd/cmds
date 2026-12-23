/* libmd API of SHA512 as Apple's libSystem exports it; the SDK has no header. BSD-2-Clause. */
#ifndef _PEAROS_SHA512_H_
#define _PEAROS_SHA512_H_
#include <sys/types.h>
#include <CommonCrypto/CommonDigest.h>
typedef CC_SHA512_CTX SHA512_CTX;
__BEGIN_DECLS
void SHA512_Init(SHA512_CTX *);
void SHA512_Update(SHA512_CTX *, const void *, size_t);
void SHA512_Final(unsigned char *, SHA512_CTX *);
char *SHA512_End(SHA512_CTX *, char *);
char *SHA512_Data(const void *, unsigned int, char *);
char *SHA512_File(const char *, char *);
char *SHA512_FileChunk(const char *, char *, off_t, off_t);
__END_DECLS
#endif
/* x86_64 libSystem has no SHA512_Init: CommonCrypto's functions are the ones */
#define SHA512_Init CC_SHA512_Init
#define SHA512_Update CC_SHA512_Update
#define SHA512_Final CC_SHA512_Final
