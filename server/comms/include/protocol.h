#pragma once

#include<iostream>
#include<sstream>
#include<string>
#include<vector>
#include "helper_classes.h"


namespace runner{
    enum class Status{
        Ok,
        Error,
        Died
    };

    const std::string dot = ".";

    void sendCommand(const std::string);
    void sendCommand(const std::string, const std::string&);
    void sendCommand(const std::string, const std::vector<std::string>&, const std::string&);

    data_stream read(Status&);
};