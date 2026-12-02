#ifndef CORE_SHA1_HPP 
#define CORE_SHA1_HPP 

struct Sha1Ctx{
	unsigned long h0, h1, h2, h3, h4, lenLo, lenHi;
	unsigned char buf[64];
	int idx;
};

void sha1_init(Sha1Ctx* c);
void sha1_update(Sha1Ctx* c, const unsigned char* data, unsigned long len);
void sha1_final(Sha1Ctx* c, char* hexOut);

#endif