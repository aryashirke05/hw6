#ifndef HASH_H
#define HASH_H

#include <iostream>
#include <cmath>
#include <random>
#include <chrono>

typedef std::size_t HASH_INDEX_T;

struct MyStringHash {
    HASH_INDEX_T rValues[5] { 983132572, 1468777056, 552714139, 984953261, 261934300 };
    MyStringHash(bool debug = true)
    {
        if(false == debug){
            generateRValues();
        }
    }
    // hash function entry point (i.e. this is h(k))
    HASH_INDEX_T operator()(const std::string& k) const
    {
        // Add your code here
        unsigned long long w[5] = {0, 0, 0, 0, 0};
        int end = k.length();
        int index = 4;

        // Right side
        while (end > 0 && index >= 0){
          int start = end - 6;
          if (start < 0){
            start = 0;
          }
          
          unsigned long long value = 0;

          // base 36
          for(int i = start; i < end; i++){
            int num = letterDigitToNumber(k[i]);
            value = value * 36 + num;
          }

          w[index] = value;
          end = start;
          index--;
        }

        for (int i = 0; i < 5; i++){
          std::cout << "w[" << i << "] = " << w[i] << std::endl;
        }

        // Find hash
        unsigned long long result = 0;

        for (int i = 0; i < 5; i++){
          result += w[i] * rValues[i];
        }
        return result;
    }

    // A likely helper function is to convert a-z,0-9 to an integral value 0-35
    HASH_INDEX_T letterDigitToNumber(char letter) const
    {
        // Add code here or delete this helper function if you do not want it
        letter = std::tolower(static_cast<unsigned char>(letter));
        if (letter >= 'a' && letter <= 'z'){
          return letter - 'a';
        }
        if(letter >= '0' && letter <= '9'){
          return letter - '0' + 26;
        }
        return 0;
    }

    // Code to generate the random R values
    void generateRValues()
    {
        // obtain a seed from the system clock:
        unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
        std::mt19937 generator (seed);  // mt19937 is a standard random number generator

        // Simply call generator() [it has an operator()] to get another random number
        for(int i{ 0 }; i < 5; ++i)
        {
            rValues[i] = generator();
        }
    }
};

#endif
