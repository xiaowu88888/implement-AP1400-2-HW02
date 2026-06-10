//关于.h和.cpp
//不要在.h中包含太多文件，尤其注意循环嵌套的问题
//可以通过对其他文件类的声明来解决
//.cpp要包含所有要使用到的头文件

#ifndef SERVER_H
#define SERVER_H

#include <bits/stdc++.h>

class Client;

class Server
{
public:
	Server();

	//add_client: 创建一个新的Client和特有的id，若id已经存在，添加4个随机数字在id后面
	std::shared_ptr<Client> add_client(std::string id);

	//使用id获得指向用户的指针
	std::shared_ptr<Client> get_client(std::string id) const;

	//获得钱包的钱
	double get_wallet(std::string id) const;

	//每条交易有3个属性
	//sender的id，receiver的id，交易的钱
	//用string：“sender-receiver-money”来表示这条交易
	//函数将实现功能看这条交易是否符合标准，否则throw a runtime error
	bool parse_trx(std::string trx, std::string& sender, std::string& receiver, double& value);
	

	//每个client可以加一条transaction
	//只有在验证了发件人的签名并确认有足够的钱后才能处理交易
	bool add_pending_trx(std::string trx, std::string signature);

	//每笔交易在被mine前处于待处理转态
	//要进行mine，需要将所有的交易组合在一起，无缝拼接，称为mempool
	//在这个字符串结尾加一个称为nonce的随机数
	//服务器生成mempool并且向每个客户端请求一个随机数，计算最终字符串的SHA256
	//若生成的前10位数字中有连续的3个0，则mine成功
	//请求正确随机数的客户将获得6.25coins
	//所有交易的待处理状态移除，打印miner的id返回这个nonce
	size_t mine();

	friend void show_wallets(const Server& server);

private:

    //将客户和它的钱包对应关系
	std::map<std::shared_ptr<Client>, double> clients; 
};

//存储待处理信息
extern std::vector<std::string> pending_trxs;

void  show_wallets(const  Server& serve);
 
//以下是自己添加的部分，为了简化部分代码

#endif //SERVER_H