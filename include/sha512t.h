/* libmd API of SHA512_256 as Apple's libSystem exports it; the SDK has no header. BSD-2-Clause. */
#ifndef _PEAROS_SHA512T_H_
#define _PEAROS_SHA512T_H_
#include <sys/types.h>
#include <CommonCrypto/CommonDigest.h>
typedef CC_SHA512_CTX SHA512_256_CTX;
__BEGIN_DECLS
void SHA512_256_Init(SHA512_256_CTX *);
void SHA512_256_Update(SHA512_256_CTX *, const void *, size_t);
void SHA512_256_Final(unsigned char *, SHA512_256_CTX *);
char *SHA512_256_End(SHA512_256_CTX *, char *);
char *SHA512_256_Data(const void *, unsigned int, char *);
char *SHA512_256_File(const char *, char *);
char *SHA512_256_FileChunk(const char *, char *, off_t, off_t);
typedef CC_SHA512_CTX SHA512_224_CTX;
void SHA512_224_Init(SHA512_224_CTX *);
void SHA512_224_Update(SHA512_224_CTX *, const void *, size_t);
void SHA512_224_Final(unsigned char *, SHA512_224_CTX *);
char *SHA512_224_End(SHA512_224_CTX *, char *);
char *SHA512_224_Data(const void *, unsigned int, char *);
char *SHA512_224_File(const char *, char *);
char *SHA512_224_FileChunk(const char *, char *, off_t, off_t);
__END_DECLS
#endif
