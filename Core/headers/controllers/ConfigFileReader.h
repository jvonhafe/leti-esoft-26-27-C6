#ifndef CONFIGFILEREADER_H
#define CONFIGFILEREADER_H

#include <algorithm>
#include <cctype>
#include <fstream>
#include <string>

struct ConfigObject {
    std::string persistenceMode;
};

class ConfigFileReader {
public:
    ConfigObject getDefault() const {
        ConfigObject out;
        out.persistenceMode = "MEMORY";
        return out;
    }

    ConfigObject readConfig(const std::string& fileName) const {
        ConfigObject out = getDefault();
        std::ifstream cFile(fileName);
        if (!cFile.is_open()) {
            return out;
        }

        std::string line;
        while (std::getline(cFile, line)) {
            auto begin = line.find_first_not_of(" \f\t\v\r");
            if (begin == std::string::npos || line[begin] == '#') {
                continue;
            }
            auto spacePos = line.find(' ', begin);
            if (spacePos == std::string::npos) {
                continue;
            }
            std::string key = line.substr(begin, spacePos - begin);
            std::transform(key.begin(), key.end(), key.begin(),
                           [](unsigned char c) { return static_cast<char>(std::toupper(c)); });

            auto valBegin = line.find_first_not_of(" \t", spacePos);
            auto valEnd = line.find_last_not_of(" \t\r");
            if (valBegin != std::string::npos && key == "PERSISTENCE_MODE") {
                out.persistenceMode = line.substr(valBegin, valEnd - valBegin + 1);
            }
        }
        return out;
    }
};

#endif // CONFIGFILEREADER_H
