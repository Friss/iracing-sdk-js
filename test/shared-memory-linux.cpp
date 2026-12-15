#include "../src/cpp/platform/platform.h"
#include <cassert>
#include <string>

int main()
{
    const auto name = "/irsdk-test-" + std::to_string(getpid());
    const int fd = shm_open(name.c_str(), O_CREAT | O_EXCL | O_RDWR, 0600);
    assert(fd >= 0);
    const int resized = ftruncate(fd, 1);
    close(fd);

    platform::SharedMemory mapping;
    const bool opened = resized == 0 && mapping.open(name.c_str());
    shm_unlink(name.c_str());
    assert(opened && mapping.size() == 1);

    // Check the actual mapping. Clearing the wrapper's pointer alone can
    // make isOpen() return false even when munmap failed.
    void *address = mapping.getData();
    unsigned char residency;
    assert(mincore(address, 1, &residency) == 0);
    mapping.close();
    assert(mincore(address, 1, &residency) == -1 && errno == ENOMEM);
    assert(!mapping.isOpen() && mapping.size() == 0);
}
