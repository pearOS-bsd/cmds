/* libmd API of SHA224 as Apple's libSystem exports it; the SDK has no header. BSD-2-Clause. */
#ifndef _PEAROS_SHA224_H_
#define _PEAROS_SHA224_H_
#include <sys/types.h>
#include <CommonCrypto/CommonDigest.h>
typedef CC_SHA256_CTX SHA224_CTX;
__BEGIN_DECLS
void SHA224_Init(SHA224_CTX *);
void SHA224_Update(SHA224_CTX *, const void *, size_t);
void SHA224_Final(unsigned char *, SHA224_CTX *);
char *SHA224_End(SHA224_CTX *, char *);
char *SHA224_Data(const void *, unsigned int, char *);
char *SHA224_File(const char *, char *);
char *SHA224_FileChunk(const char *, char *, off_t, off_t);
__END_DECLS
#endif
/* x86_64 libSystem has no SHA224_Init: CommonCrypto's functions are the ones */
#define SHA224_Init CC_SHA224_Init
#define SHA224_Update CC_SHA224_Update
#define SHA224_Final CC_SHA224_Final
