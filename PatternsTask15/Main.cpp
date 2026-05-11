#include <iostream>
#include <string>

using namespace std;

// Proxy Pattern

class IServer
{
public:
    virtual void connect() = 0;

    virtual ~IServer() {}
};

class MainServer : public IServer
{
public:
    void connect() override
    {
        cout << "[SERVER] Connection successful\n";
    }
};

class SecureServer : public IServer
{
    MainServer* server;

    string secretCode;

public:
    SecureServer()
    {
        server = nullptr;

        secretCode = "qwerty123";
    }

    ~SecureServer()
    {
        delete server;
    }

    void connect() override
    {
        string input;

        bool success = false;

        for (int i = 1; i <= 3; i++)
        {
            cout << "Enter password: ";

            cin >> input;

            if (input == secretCode)
            {
                cout << "Correct password\n";

                if (server == nullptr)
                {
                    server =
                        new MainServer();
                }

                server->connect();

                success = true;

                break;
            }
            else
            {
                cout << "Attempt "
                    << i
                    << " failed\n";
            }
        }

        if (!success)
        {
            cout << "[SERVER] Access blocked\n";
        }
    }
};

int main()
{
    IServer* server =
        new SecureServer();

    server->connect();

    delete server;

    return 0;
}