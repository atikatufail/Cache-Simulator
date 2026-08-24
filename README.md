## Build (Linux)
```bash
sudo apt update
sudo apt install -y qt6-base-dev cmake g++ ninja-build
cd CacheSimulator
mkdir build && cd build
cmake .. -G Ninja
ninja
./CacheSimulator
```



