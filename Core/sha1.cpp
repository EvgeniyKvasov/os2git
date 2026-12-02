#include <stdio.h>
#include "sha1.hpp"

unsigned long rotl32(unsigned long x, int n){
	return (x << n) | (x >> (32 - n));
}

void sha1_init(Sha1Ctx* c){
	c->h0 = 0x67452301;
    c->h1 = 0xEFCDAB89;
    c->h2 = 0x98BADCFE;
    c->h3 = 0x10325476;
    c->h4 = 0xC3D2E1F0;
	c->lenLo = 0; 
	c->lenHi = 0;
	c->idx = 0;
}

void sha1_block(Sha1Ctx* c){
	unsigned long w[80];
	int i;
	
	for(i = 0; i < 16; i++){
		w[i] = ((unsigned long)c->buf[i*4] << 24) | 
       ((unsigned long)c->buf[i*4+1] << 16) | 
       ((unsigned long)c->buf[i*4+2] << 8) | 
       ((unsigned long)c->buf[i*4+3]);
	}
	
	for(i = 16; i < 80; i++){
		w[i] = rotl32(w[i-3] ^ w[i-8] ^ w[i-14] ^ w[i-16], 1);
	}
	
	unsigned long a = c->h0;
	unsigned long b = c->h1;
	unsigned long cc = c->h2;
	unsigned long d = c->h3;
	unsigned long e = c->h4;
	
	unsigned long f, k;
	
	for(i = 0; i < 80; i++){
		if(i < 20){
		f = (b & cc) | ((~b) & d);
		k = 0x5A827999;
	}else if(i < 40){
		f = b ^ cc ^ d;
		k = 0x6ED9EBA1;
	}else if(i < 60){
		f = (b & cc) | (b & d) | (cc & d);
		k = 0x8F1BBCDC;
	}else{
		f = b ^ cc ^ d;
        k = 0xCA62C1D6;
	}
	
	unsigned long temp = rotl32(a, 5) + f + e + k + w[i];
	
	e = d;
	d = cc;
	cc = rotl32(b, 30);
	b = a;
	a = temp;
	}
	
	c->h0 += a;
	c->h1 += b;
	c->h2 += cc;
	c->h3 += d;
	c->h4 += e;
}

void sha1_update(Sha1Ctx* c, const unsigned char* data, unsigned long len){
	for(unsigned long i = 0; i < len; i++){
		c->buf[c->idx] = data[i];
		c->lenLo += 8;
		
		if(c->lenLo == 0){
			c->lenHi++;
		} 
		
		c->idx++;
		
		if(c->idx == 64){
			sha1_block(c);
			c->idx = 0;
		}
	}
}

void sha1_final(Sha1Ctx* c, char* hexOut){
	c->buf[c->idx++] = 0x80;
	
	if(c->idx > 56){
		while(c->idx < 64){
			c->buf[c->idx++] = 0;
		}
		
		sha1_block(c);
		c->idx = 0;
	}
	
	while(c->idx < 56){
		c->buf[c->idx++] = 0;
	}
	
	c->buf[56] = (unsigned char)(c->lenHi >> 24);
	c->buf[57] = (unsigned char)(c->lenHi >> 16);
	c->buf[58] = (unsigned char)(c->lenHi >> 8);
	c->buf[59] = (unsigned char)(c->lenHi);
	c->buf[60] = (unsigned char)(c->lenLo >> 24);
	c->buf[61] = (unsigned char)(c->lenLo >> 16);
	c->buf[62] = (unsigned char)(c->lenLo >> 8);
	c->buf[63] = (unsigned char)(c->lenLo);
	
	sha1_block(c);
	sprintf(hexOut, "%08lx%08lx%08lx%08lx%08lx", c->h0, c->h1, c->h2, c->h3, c->h4);
}