#ifndef CLIENT_H
#define CLIENT_H

#include <bits/stdc++.h>

class Server;

class Client
{
public:

    //使用输入值创建分配指定的变量id
	Client(std::string id, const Server& server);

	//获得id
	std::string get_id() const;

	//获得公钥
	std::string get_publickey() const;

	//获得钱
	double get_wallet() const;

	//使用私钥对输入进行签名并返回签名
	std::string sign(std::string txt);

	//在server中创建一条交易
	//并对最终交易字符串进行签名
	//使用你的签名和交易签名创建一个待处理信息使用add_pending_trx
	bool transfer_money(std::string receiver, double value);

	//返回mine需要的nunce
	size_t generate_nonce();

private:
	Server const* const server;
	const std::string id;
	std::string public_key;
	std::string private_key;
};


#endif //CLIENT_H