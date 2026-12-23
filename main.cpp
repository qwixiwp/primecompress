/*
 bit packed wheel sieve
 mod 30
 
 900 000 000 numbers
 46009215 primes, 30mb
 1.53364 primes per byte
 
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <random>
#include <bit>


bool isPrime(const std::vector<uint8_t> &primes, uint64_t number){
    
    static constexpr uint8_t masks[30] = {
        0, 1, 0, 0, 0, 0, 0, 2, 0, 0,
        0, 4, 0, 8, 0, 0, 0, 16, 0, 32,
        0, 0, 0, 64, 0, 0, 0, 0, 0, 128
    };
    
    return primes[number / 30] & masks[number % 30];
}

void buildPrimes(std::vector<uint8_t> &primes){
    
    constexpr uint64_t endNumber = 900000000; //30mb file

    std::vector<bool> sieve(endNumber + 1, true);

    sieve[1] = false;
    
    for (uint64_t i = 7; i * i <= endNumber; i += 2) {
        if (sieve[i]) {
            for (uint64_t bucket = i * i; bucket <= endNumber; bucket += i + i) {
                sieve[bucket] = false;
            }
        }
    }
    
    constexpr uint64_t indexes = endNumber / 30;
    primes.resize(indexes);
    
    uint64_t position = 0;
    for(uint64_t i = 0; i < indexes; i++){
        uint8_t b = 0;
        
        b |= sieve[position + 1];
        b |= sieve[position + 7] << 1;
        b |= sieve[position + 11] << 2;
        b |= sieve[position + 13] << 3;
        b |= sieve[position + 17] << 4;
        b |= sieve[position + 19] << 5;
        b |= sieve[position + 23] << 6;
        b |= sieve[position + 29] << 7;
        
        primes[i] = b;
        
        position += 30;
    }

}

bool writePrimes(std::vector<uint8_t> &primes){
    
    buildPrimes(primes);
    
    std::ofstream file("primes.bin", std::ios::binary);
    file.write(reinterpret_cast<const char*>(primes.data()), primes.size());
    file.close();
    return file.good();
}


bool loadPrimes(std::vector<uint8_t> &primes){
    
    std::ifstream file("primes.bin", std::ios::binary | std::ios::ate);
    
    if(file.is_open()){
        const std::streamoff size = file.tellg();
        if(size < 0){
            std::cout << "something went wrong\n";
            return false;
        }
        
        primes.resize(static_cast<std::size_t>(size));
        file.seekg(0, std::ios::beg);
        
        if (!file.read(reinterpret_cast<char*>(primes.data()), size)){
            std::cout << "unable to read file!\n";
            return false;
        }
        else{
            std::cout << "loaded file!\n";
        }
            
    }
    else{
        std::cout << "no file, building primes\n";
        return(writePrimes(primes));
    }
    
    return true;
}


int main(int argc, const char * argv[]) {
    
    std::vector<uint8_t> primes;
    
    if(!loadPrimes(primes)){
        return EXIT_FAILURE;
    }
    if(primes.empty()){
        return EXIT_FAILURE;
    }
    
    
    uint64_t count = 3;
    for (uint8_t byte : primes) {
        count += std::popcount(byte);
    }
    std::cout << count << " primes, " << primes.size() / 1000000 << "mb\n";
    std::cout << static_cast<double>(count) / primes.size() << " primes per byte\n\n";
    
    
    //detects primes for  7 and upward
    for(uint64_t i = 7; i < 100; i++){
        if(isPrime(primes, i)){
            std::cout << i << "\n";
        }
    }
    
    const uint64_t maxNumber = primes.size() * 30 - 1;
    std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<std::uint64_t> dist(1, maxNumber);
    
    for(uint64_t i = 0; i < 1000; i++){
        uint64_t random = dist(gen);
        if(isPrime(primes, random)){
            std::cout << "Random prime: " << random << "\n";
        }
    }


    return EXIT_SUCCESS;
}
