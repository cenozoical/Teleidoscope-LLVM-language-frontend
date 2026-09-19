//
// Created by vuk on 9/5/26.
//

#include "preprocessor.h"
#include <iostream>
#include <fstream>
std::stringstream preprocessor::process(const std::string &path) {
    std::ifstream input(path);
    std::stringstream newStream;
    if (!input.is_open()) {
        std::cerr << "File " << path << " could not open." << std::endl;
        return {};
    }
    std::string line;
    int scopeLevel = 0;// the level of nesting in the previous line of source code
    while (std::getline(input, line)) {
        std::string newString;

        int oldScopeLevel = scopeLevel;//save it in case the whitespace line is ignored
        int tabCount = 0; //number of '\t' characters at the beginning of the current line
        bool nonWhite = false; //does the current string have any non white characters
        bool tabulations = true; //have we encountered only '\t' character thus far
        for (char c: line) {
            if (c == '\t' && tabulations) {
                tabCount++;
            }
            else if (tabulations) {
                tabulations = false;
                if (tabCount > scopeLevel)
                    do newString.push_back('\x01'); while (++scopeLevel != tabCount);
                else if (tabCount < scopeLevel)
                    do newString.push_back('\x02'); while (--scopeLevel != tabCount);


            }
            if (c != '\t' && c != '\r' && c != ' ') nonWhite = true;
            newString.push_back(c);


        }
        if (nonWhite) newStream << newString << std::endl;
        else {
            /*
             *empty lines are ignored but we insert \x03.
             *so that antlr4 can increase the line count anyways
             **/
            scopeLevel = oldScopeLevel;
            newStream << '\x03';
        }

    }
    while (scopeLevel-- > 0) {
        newStream << '\x02';
    }
    return newStream;
}

preprocessor & preprocessor::getPreprocessor() {
    static preprocessor pp;
    return pp;
}
