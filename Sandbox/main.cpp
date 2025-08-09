#include "VirtualFileSystem.h"
#include <iostream>

void TestVFS() {
    VirtualFileSystem vfs;
    // Store asset natively
    std::vector<uint8_t> assetData = {1,2,3,4,5};
    vfs.StoreAsset("test.bin", assetData);

    // Create and save pack file
    auto pack = std::make_shared<PackFile>();
    pack->AddAsset("asset1", assetData);
    pack->Save("assets.pack");

    // Mount pack file
    auto loadedPack = std::make_shared<PackFile>();
    loadedPack->Load("assets.pack");
    vfs.MountPackFile("pack", loadedPack);

    // Load asset from pack
    auto loaded = vfs.LoadAsset("pack/asset1");
    std::cout << "Loaded asset from pack, size: " << loaded.size() << std::endl;

    // Async load
    auto future = vfs.LoadAssetAsync("pack/asset1");
    auto asyncLoaded = future.get();
    std::cout << "Async loaded asset, size: " << asyncLoaded.size() << std::endl;
}

int main() {
    TestVFS();
    return 0;
}