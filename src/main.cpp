
#include <iostream>
#include <gtest/gtest.h>
#include "client.h"
#include "server.h"

void  show_pending_transactions()
 {
 	std::cout  <<  std::string(20, '*') <<  std::endl;
 	for(const  auto& trx : pending_trxs)
 		std::cout << trx <<  std::endl;
 	std::cout  <<  std::string(20, '*') <<  std::endl;
 }

int main(int argc, char **argv)
{
    if (true) // make false to run unit-tests
    {
    Server server;

    auto ali = server.add_client("ali");
    auto hamed = server.add_client("hamed");
    auto maryam = server.add_client("maryam");

    show_wallets(server);

    std::cout << "ali wallet: " << server.get_wallet("ali") << std::endl;
    std::cout << "hamed wallet: " << server.get_wallet("hamed") << std::endl;
    std::cout << "maryam wallet: " << server.get_wallet("maryam") << std::endl;
    }
    else
    {
        ::testing::InitGoogleTest(&argc, argv);
        std::cout << "RUNNING TESTS ..." << std::endl;
        int ret{RUN_ALL_TESTS()};
        if (!ret)
            std::cout << "<<<SUCCESS>>>" << std::endl;
        else
            std::cout << "FAILED" << std::endl;
    }
    return 0;   
}