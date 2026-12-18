#ifndef HASH_H
#define HASH_H

#include <iostream>
#include <cmath>
#include <random>
#include <chrono>
#include <string>
#include <cctype>

typedef std::size_t HASH_INDEX_T;

struct MyStringHash {
    HASH_INDEX_T rValues[5] {
        983132572,
        1468777056,
        552714139,
        984953261,
        261934300
    };

    MyStringHash(bool debug = true)
    {
        if(false == debug){
            generateRValues();
        }
    }

    HASH_INDEX_T operator()(const std::string& k) const
    {
        unsigned long long w[5] = {0, 0, 0, 0, 0};
        int wIndex = 4;
        int end = static_cast<int>(k.size());

        while(end > 0 && wIndex >= 0)
        {
            int start = end - 6;

            if(start < 0)
            {
                start = 0;
            }

            unsigned long long value = 0;
            for(int i = start; i < end; i++)
            {
                value = value * 36ULL + letterDigitToNumber(k[i]);
            }

            w[wIndex] = value;

            wIndex--;
            end = start;
        }
        unsigned long long hashValue = 0;

        for(int i = 0; i < 5; i++)
        {
            hashValue +=
                static_cast<unsigned long long>(rValues[i]) * w[i];
        }

        return static_cast<HASH_INDEX_T>(hashValue);
    }

    HASH_INDEX_T letterDigitToNumber(char letter) const
    {
        letter = static_cast<char>(
            std::tolower(static_cast<unsigned char>(letter))
        );

        if(letter >= 'a' && letter <= 'z')
        {
            return letter - 'a';
        }

        if(letter >= '0' && letter <= '9')
        {
            return 26 + (letter - '0');
        }

        return 0;
    }

    // Code to generate the random R values
    void generateRValues()
    {
        unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();

        std::mt19937 generator(seed);
        for(int i{0}; i < 5; ++i)
        {
            rValues[i] = generator();
        }
    }
};

#endif