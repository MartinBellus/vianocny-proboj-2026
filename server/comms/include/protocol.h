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

    /// @brief Send command without payload to runner
    /// @param string command
    void sendCommand(const std::string);

    /// @brief Send command with payload to runner
    /// @param string command 
    /// @param string payload 
    void sendCommand(const std::string, const std::string&);

    /// @brief Send command with payload and arguments to runner
    /// @param string command 
    /// @param vector<string> arguments 
    /// @param string payload 
    void sendCommand(const std::string, const std::vector<std::string>&, const std::string&);

    /// @brief Read data from runner
    /// @param Status returned status
    /// @return `data_stream` containing the data
    data_stream read(Status&);
};