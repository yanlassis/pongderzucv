#pragma once
#include <map>
#include <memory>
#include <string>

struct ma_engine;

class Som {
public:
    Som();
    ~Som();

    Som(const Som&) = delete;
    Som& operator=(const Som&) = delete;

    void tocar(const std::string& evento);

private:
    std::unique_ptr<ma_engine> motor;
    bool ok = false;
    std::map<std::string, std::string> arquivos;
};
