#include "server.h"
#include "client.h"
#include "crypto.h"

std::vector<std::string> pending_trxs;

Server::Server() = default;

void  show_wallets(const  Server& server)
 {
 	std::cout << std::string(20, '*') << std::endl;
 	for(const auto& client: server.clients)
 		std::cout << client.first->get_id() <<  " : "  << client.second << std::endl;
 	std::cout << std::string(20, '*') << std::endl;
 }


std::shared_ptr<Client> Server::add_client(std::string id)
{
    std::string base_id = id;

    std::random_device de; //随机数怎么写！！！
    std::mt19937 gen(de());
    std::uniform_int_distribution<int> dist(1000, 9999);

    bool exists = true;//控制开关的写法，针对需要循环检查的情况

    while (exists) {
        exists = false;

        for (const auto& [client, money] : this->clients) {
            if (client->get_id() == id) {
                exists = true;

                int num = dist(gen);
                id = base_id + std::to_string(num);

                break;
            }
        }
    }

    std::shared_ptr<Client> res = std::make_shared<Client>(id, *this);
    this->clients[res] = 5.0;

    return res;
}

//不进行对类对象的修改操作的函数，尽可能使用const修饰
std::shared_ptr<Client> Server::get_client(std::string id) const{
	for(auto [client, money] : this->clients){
		if(id == client->get_id()){
			return client;
		}
	}
	return nullptr;
}

double Server::get_wallet(std::string id) const{
	for(auto [client, money] : this->clients){
		if(id == client->get_id()){
		    return money;
		}
	}
	return 0;
}

bool Server::parse_trx(std::string trx, std::string& sender, std::string& receiver, double& value){
	std::istringstream is(trx);

    //要求抛出错误的情况，需认真考虑每种错误，每个发生都要抛出
    if (!std::getline(is, sender, '-')) {
        throw std::runtime_error("this trx is not valid");
    }

    if (!std::getline(is, receiver, '-')) {
        throw std::runtime_error("this trx is not valid");
    }

    if (sender.empty() || receiver.empty()) {
        throw std::runtime_error("this trx is not valid");
    }

    if (!(is >> value)) {
        throw std::runtime_error("this trx is not valid");
    }

    //要考虑非常仔细
	if (value <= 0) {
    throw std::runtime_error("this trx is not valid");
    }
    char extra;
    if (is >> extra) {
        throw std::runtime_error("this trx is not valid");
    }

    return true;
}

bool Server::add_pending_trx(std::string trx, std::string signature)
{
    std::string sender, receiver;
    double value;

    parse_trx(trx, sender, receiver, value);

    auto sender_client = get_client(sender);
    auto receiver_client = get_client(receiver);

    if (sender_client == nullptr || receiver_client == nullptr) {
        throw std::runtime_error("client not found");
    }

    double pending_spent = 0;

    for (const auto& pending_trx : pending_trxs) {
        std::string p_sender;
        std::string p_receiver;
        double p_value;

        parse_trx(pending_trx, p_sender, p_receiver, p_value);

        //对函数的功能不能只看一次情况，要考虑多进行几次是否有问题
        if (p_sender == sender) {
            pending_spent += p_value;
        }
    }

    if (clients[sender_client] - pending_spent < value) {
        throw std::runtime_error("not enough money");
    }

    bool authentic = crypto::verifySignature(
        sender_client->get_publickey(),
        trx,
        signature
    );

    if (!authentic) {
        throw std::runtime_error("invalid signature");
    }

    pending_trxs.push_back(trx);

    return true;
}


size_t Server::mine(){
	std::string mempool = "";
	if(pending_trxs.empty()) throw std::logic_error("there is no transactions");
	for(auto& trx : pending_trxs){
		mempool += trx;
	} 

    while(1){
	for(auto& [client, money] : this->clients){
		size_t nonce = client->generate_nonce();
		std::string data = mempool + std::to_string(nonce);
		std::string hash256 = crypto::sha256(data);
		int count = 0;
		for(int i=0; i< (std::min(10, (int) hash256.size())); i++){
			if(hash256[i] == '0'){
				count++;
				if(count == 3){
					money += 6.25;
					for(int i=0; i<pending_trxs.size(); i++){
						std::string sender, receiver;
	                    double value;

                        parse_trx(pending_trxs[i], sender, receiver, value);

						this->clients[get_client(sender)] -= value;
						this->clients[get_client(receiver)] += value;
					}
					std::cout << client->get_id() << std::endl;
					pending_trxs.clear();
					return nonce;
				}
			}else{
				count = 0;
			}
		}
	}
}
	return 0;
}
