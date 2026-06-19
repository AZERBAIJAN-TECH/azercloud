#include "cpr/cpr.h"
#include "../api.h"

std::string Api::getClientID() {
    auto headers = cpr::Header{{"User-Agent", DEFAULT_USER_AGENT}};
    auto r = cpr::Get(
        cpr::Url{"https://soundcloud.com"},
        headers
        );

    if (r.status_code != 200) {
        return "ERROR";
    }

    std::smatch matches;
    std::string text = r.text;
    std::string::const_iterator search_start(text.cbegin());
    std::vector<std::string> script_urls;

    while (std::regex_search(search_start, text.cend(), matches, ASSETS_SCRIPTS_REGEX)) {
        script_urls.push_back(matches[1].str());
        search_start = matches.suffix().first;
    }

    std::string url = matches[1].str();

    r = cpr::Get(
        cpr::Url{url},
        headers
        );

    std::string last_url;
    for (const auto& url : script_urls) {
        last_url = url;
        cpr::Response script_response = cpr::Get(
            cpr::Url{url},
            headers
            );

        if (script_response.status_code != 200) {
            continue;
        }

        std::smatch client_id_match;
        if (std::regex_search(script_response.text, client_id_match, CLIENT_ID_REGEX)) {
            return client_id_match[1].str();
        }
    }

    return "ERROR";
}
