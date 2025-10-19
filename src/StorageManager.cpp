#include "../include/StorageManager.hpp"
#include <stdexcept>

StorageManager::StorageManager(){}

void StorageManager::AddAllStorageCapacity(int capacity){
    for (auto &storage : storages){
        storage = Storage(storage.getType(), storage.getCapacity() + capacity);
    }
}
void StorageManager::moveCapacity(StorageType fromType, StorageType toType, int moveCapacity){
    // Find the storage objects by type
    auto fromIt = std::find_if(storages.begin(), storages.end(),
        [fromType](const Storage& s) { return s.getType() == fromType; });
    
    auto toIt = std::find_if(storages.begin(), storages.end(),
        [toType](const Storage& s) { return s.getType() == toType; });
    
    // Check if both storage types exist
    if (fromIt == storages.end() || toIt == storages.end()) {
        throw std::invalid_argument("Storage type not found");
    }
    
    // Check if source has enough capacity
    if (fromIt->getCapacity() < moveCapacity) {
        throw std::invalid_argument("Insufficient capacity in source storage");
    }
    
    // Move capacity
    *fromIt = Storage(fromIt->getType(), fromIt->getCapacity() - moveCapacity);
    *toIt = Storage(toIt->getType(), toIt->getCapacity() + moveCapacity);
}

std::vector<Storage>& StorageManager::getStorages() {
    return storages;
}
