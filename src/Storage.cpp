#include "../include/Storage.hpp"
#include <algorithm>
#include <stdexcept>

Storage::Storage(StorageType storageType){
    this -> type = storageType;
    this -> amount = 0;
    this -> capacity = 10;
}

Storage::Storage(StorageType storageType, int storageCapacity){
    this -> type = storageType;
    this -> amount = 0;
    this -> capacity = storageCapacity;
}

void Storage::add(std::string snackName){
    if (amount + 1 <= capacity){
        for (auto &snack: snacks){
            if (snack.getName() == snackName){
                snack.setAmount(snack.getAmount() + 1);
                amount += 1;
                return;
            }
        }
    }
    else {
        throw std::invalid_argument("Storage capacity exceeded");
    }
    Snack newSnack(snackName);
    snacks.push_back(newSnack);
    amount += 1;
}

void Storage::add(std::string snackName, int snackAmount){
    if (amount + snackAmount <= capacity){
        for (auto &snack: snacks){
            if (snack.getName() == snackName){
                snack.setAmount(snack.getAmount() + 1);
                amount += snackAmount;
                return;
            }
        }
    }
    else {
        throw std::invalid_argument("Storage capacity exceeded");
    }
    Snack newSnack(snackName);
    snacks.push_back(newSnack);
    amount += snackAmount;
}

void Storage::eat(std::string snackName, int snackAmount){}

void Storage::eatFirst(int snackAmount){
    if(snacks.empty()){
        throw std::invalid_argument("Storage is empty");
    }
    else{
        Snack &firstSnack = snacks.front();
        if(firstSnack.getAmount() >= snackAmount){
            firstSnack.setAmount(firstSnack.getAmount() - snackAmount);
            if(firstSnack.getAmount() == 0){
                snacks.erase(snacks.begin());
                return;
            }
            amount -= snackAmount;
        }   
        else{
            throw std::invalid_argument("Not enough snack amount to eat");
        }
    }
}

void Storage::eatLast(int snackAmount){
    if(snacks.empty()){
        throw std::invalid_argument("Storage is empty");
    }
    else{
        Snack &lastSnack = snacks.back();
        if(lastSnack.getAmount() >= snackAmount){
            lastSnack.setAmount(lastSnack.getAmount() - snackAmount);
            if(lastSnack.getAmount() == 0){
                snacks.erase(snacks.end());
                return;
            }
            amount -= snackAmount;
        }   
        else{
            throw std::invalid_argument("Not enough snack amount to eat");
        }
    }
}

void Storage::sortByAmount(){
    std::sort(snacks.begin(), snacks.end(), [](Snack &a, Snack &b){
        return a.getAmount() < b.getAmount();
    });
}

void Storage::sortBySnackName(){
    std::sort(snacks.begin(), snacks.end(), [](Snack &a, Snack &b){
        return a.getName() < b.getName();
    });
}

void Storage::clear(){
    snacks.clear();
    amount = 0;
}

int Storage::getAmount() const{
    return amount;
}

int Storage::getCapacity() const{
    return capacity;

}

StorageType Storage::getType() const{
    return type;
}

const std::vector<Snack>& Storage::getSnacks() const {
    return snacks;
}

void Storage::setCapacity(int storageCapacity) {
    capacity = storageCapacity;
}