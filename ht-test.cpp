#include "ht.h"
#include "hash.h"
#include <unordered_map>
#include <iostream>
#include <utility>
#include <string>
#include <sstream>
#include <functional>
using namespace std;
int main()
{
    DoubleHashProber<std::string, MyStringHash > dh;
    HashTable<
        std::string, 
        int, 
        DoubleHashProber<std::string, MyStringHash >, 
        std::hash<std::string>, 
        std::equal_to<std::string> > ht(0.7, dh);

    // This is just arbitrary code. Change it to test whatever you like about your 
    // hash table implementation.
    for(size_t i = 0; i < 10; i++){
        std::stringstream ss;
        ss << "hi" << i;
        ht.insert({ss.str(), i});
    }
    if( ht.find("hi1") != nullptr ){
        cout << "Found hi1" << endl;
        ht["hi1"] += 1;
        cout << "Incremented hi1's value to: " << ht["hi1"] << endl;
    }
    if( ht.find("doesnotexist") == nullptr ){
        cout << "Did not find: doesnotexist" << endl;
    }
    cout << "HT size: " << ht.size() << endl;
    ht.remove("hi7");
    ht.remove("hi9");
    cout << "HT size: " << ht.size() << endl;
    if( ht.find("hi9") != nullptr ){
        cout << "Found hi9" << endl;
    }
    else {
        cout << "Did not find hi9" << endl;
    }
    ht.insert({"hi7",17});
    cout << "size: " << ht.size() << endl;

    for ( int i = 0; i < 100; i++){
      string key = "test" + to_string(i);
      ht.insert({key, i});
    }
    cout<< " Final size: " << ht.size() << endl;
    
    NoSpaceProber<string> np;
    HashTable<string, int, NoSpaceProber<string>> test(0.9, np);
    try{
      test.insert({"apple", 10});
    }
    catch (const logic_error& e){
      cout <<"Successfully caught: " << e.what() << endl;
    }

    HashTable<string, int> testDeleted(0.5);
    for (int i=0; i < 6; i++){
      testDeleted.insert({"key" + to_string(i), i});
    }
    testDeleted.remove("key1");
    testDeleted.remove("key2");

    testDeleted.insert({"newkey", 100});

    cout << "Final size: " << testDeleted.size() << endl;
    cout << "key1 exists: " << (testDeleted.find("key1") != nullptr) << endl;
    cout << "key2 exists: " << (testDeleted.find("key2") != nullptr) << endl;
    return 0;

}
