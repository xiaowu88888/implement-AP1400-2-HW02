#include "client.h"
#include "crypto.h"
#include "server.h"


Client::Client(std::string id, const Server& server) : id(id), server(&server){
    crypto::generate_key(this->public_key, this->private_key);
}

std::string Client::get_id() const{
    return this->id;
}

std::string Client::get_publickey() const{
    return this->public_key;
}

double Client::get_wallet() const{
    //等价于const Server* const server
    //第一个const修饰Server，表示该Server不能修改
    //第二个const修饰server，表示该server指向对象不能修改
    Server const* const server = this->server;

    return server->get_wallet(this->get_id());

}

std::string Client::sign(std::string txt){
    return crypto::signMessage(this->private_key, txt);
}

//这里的server是const实在是太难受了，const_cast可以去掉const属性
bool Client::transfer_money(std::string receiver, double value){
    Server const* const server = this->server;
    std::string trx  = this->get_id() + "-" + receiver + "-" + std::to_string(value);

    Server* const temp_server = const_cast<Server* const>(server);

    return temp_server->add_pending_trx(trx, this->sign(trx));
}


size_t Client::generate_nonce(){
    std::random_device rd;
    std::mt19937 gen(rd());

    std::uniform_int_distribution<int> dist(
        1,
        std::numeric_limits<int>::max()
    );

    return dist(gen);
}
