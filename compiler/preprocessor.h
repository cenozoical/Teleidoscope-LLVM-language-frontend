//
// Created by vuk on 9/5/26.
//

#ifndef TELEIDOSCOPE_PREPROCESSOR_H
#define TELEIDOSCOPE_PREPROCESSOR_H

#include <sstream>
class preprocessor {
    preprocessor () = default;
public:

    std::stringstream process(const std::string&);

    static preprocessor & getPreprocessor();

    preprocessor(const preprocessor&) = delete;
    preprocessor& operator=(const preprocessor&) = delete;
    preprocessor(preprocessor&&) = delete;
    preprocessor& operator=(preprocessor&&) = delete;
};


#endif //TELEIDOSCOPE_PREPROCESSOR_H
