#pragma once
#include <string>
#include <regex>

const std::string DEFAULT_USER_AGENT = "Mozilla/5.0 (Windows NT 10.0; Win64; x64; rv:93.0) Gecko/20100101 Firefox/93.0";

const std::regex ASSETS_SCRIPTS_REGEX(R"(src=\"(https:\/\/a-v2\.sndcdn\.com/assets/.*\.js)\")");

const std::regex CLIENT_ID_REGEX(R"(client_id:\"([^\"]+)\")");

class Api {
public:
    static std::string getClientID();
};