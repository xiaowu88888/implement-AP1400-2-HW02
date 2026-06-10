#ifndef CRYPTO_H
#define CRYPTO_H

#include <iostream>
#include <string.h>
#include <openssl/aes.h>
#include <openssl/evp.h>
#include <openssl/rsa.h>
#include <openssl/pem.h>
#include <openssl/ssl.h>
#include <openssl/bio.h>
#include <openssl/err.h>
#include <assert.h>

namespace crypto{

  //创建私钥对象
  RSA* createPrivateRSA(std::string key);

  //创建公钥对象
  RSA* createPublicRSA(std::string key);

  //用私钥对信息进行签名
  bool RSASign( RSA* rsa,
                const unsigned char* Msg,
                size_t MsgLen,
                unsigned char** EncMsg,
                size_t* MsgLenEnc);

  //用公钥验证签名是否正确
  bool RSAVerifySignature( RSA* rsa,
                          unsigned char* MsgHash,
                          size_t MsgHashLen,
                          const char* Msg,
                          size_t MsgLen,
                          bool* Authentic);

  //将二进制签名数据变成Base64字符串
  void Base64Encode( const unsigned char* buffer,
                    size_t length,
                    char** base64Text);
  
                    //计算Base64解码后的内存空间
  size_t calcDecodeLength(const char* b64input);

  //还原为二进制
  void Base64Decode(const char* b64message, unsigned char** buffer, size_t* length);

  //用私钥对plainText签名并返回Base64字符串
  std::string signMessage(std::string privateKey, std::string plainText);

  //验证签名
  bool verifySignature(std::string publicKey, std::string plainText, std::string signatureBase64);

  const char* keyFromRSA(RSA* rsa, bool isPrivate);

  //产生公钥和私钥
  void generate_key(std::string& public_key, std::string& private_key);

  //计算其sha256值
  std::string sha256(std::string s);

}
#endif //CRYPTO_H