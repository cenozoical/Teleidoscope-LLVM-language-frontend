//
// Created by vuk on 9/13/26.
//

#ifndef TELEIDOSCOPE_UTILITIES_H
#define TELEIDOSCOPE_UTILITIES_H
#include <any>
#include <iostream>
namespace utilities {
    template <typename targetType> targetType any_cast(const std::any & arg) {
        try {
            return std::any_cast<targetType>(arg);
        }
        catch (std::bad_any_cast &e){
            std::cerr << "bad any_cast: tried to convert " << arg.type().name() << " to " << typeid(targetType).name() << std::endl;
            std::exit(9);
        }

    }

}


#endif //TELEIDOSCOPE_UTILITIES_H
