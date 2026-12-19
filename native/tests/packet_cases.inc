// Guest layouts from higdma.c, hhpartic.c, hhprim3d.c and hhmodel.c.
// Each function's worker has a private initial image. Each invocation gets
// a fresh copy, so the two output buffers can be shared between cases.
std::vector<Case> packetCases(eva2_native::Function &f, Harness &h)
{
    constexpr uint32_t out = kBuffers + 0x30000;
    auto &image = h.initial;
    const auto put = [&](uint32_t addr, uint32_t value) {
        std::memcpy(&image.at(addr), &value, sizeof(value));
    };
    std::fill_n(image.begin() + kBuffers, 0x40000, 0);
    std::fill_n(image.begin() + out, 0x10000, 0xA5);
    std::vector<Case> cases;
    if (f.guest == 0x1099D8)
    {
        put(0x231B90, kBuffers);
        put(kBuffers, out);
        put(kBuffers + 4, out + 16);
        put(kBuffers + 8, 127);
        cases.push_back({&f, {}, {}, {}});
    }
    for (uint32_t i = 0; i < 6 && f.guest != 0x1099D8; ++i)
    {
        const uint32_t self = kBuffers + i * 0x8000, work = self + 0x200;
        const uint32_t mat = self + 0x500, mesh = self + 0x800;
        put(self + 228, work);
        Case c{&f, {self}, {}, {}};
        if (f.guest == 0x139280 || f.guest == 0x1396A0)
        {
            // Quad batches hold 52 points. Lines pack whole trails up to 122.
            const bool line = f.guest == 0x1396A0;
            const uint32_t trail = i < 3 ? 1 : 4;
            const uint32_t block = line ? 122 / trail * trail : 52;
            const uint32_t count = block / trail + i % 3 - 1;
            const uint32_t points = count * trail;
            const uint32_t bytes = 0x160 + points * (line ? 32 : 64) + (points + block - 1) / block * 48;
            put(work, count);
            put(work + 0x34, trail - 1);
            put(work + 0x58, out);
            put(work + 0x5C, out + bytes);
        }
        else if (f.guest == 0x13C8D8)
        {
            const uint32_t count = 67 + i % 3;
            const uint32_t bytes = 0x150 + (count + 67) / 68 * 0x60;
            put(work, mat);
            put(mat + 308, i < 3 ? 0 : self + 0x700);
            put(work + 8, count);
            put(work + 16, self + 0x1000);
            put(work + 20, self + 0x2000);
            put(work + 24, out);
            put(work + 28, out + bytes);
            c.integers.push_back(3);
        }
        else if (f.guest == 0x11AC60 || f.guest == 0x11BA08)
        {
            const bool skinned = i >= 3;
            const uint32_t batch = skinned ? 24 : 40;
            const uint32_t count = i % 3 == 0 ? batch + 2 : i % 3 == 1 ? batch + 3 : 2 * batch + 3;
            put(work + 256, mesh);
            for (unsigned j = 0; j < 4; ++j) put(work + 260 + 4 * j, self + 0x1000 + j * 0x1000);
            put(work + 316, self + 0x5000);
            put(work + 420, self + 0x400);
            put(self + 0x400, mat);
            put(mat + 308, self + 0x700);
            put(mesh + 4, skinned ? 0x02010101 : 0x00010101);
            put(mesh + 8, count | (skinned ? 0x20000 : 0));
            put(mesh + 32, 0x80);
            image[mesh + 53] = 33;
            image[mesh + 54] = 109;
            put(mesh + 0x84, count);
            put(mesh + 0x88, skinned ? 0xFFFF0100 : 0xFFFFFFFF);
            put(mesh + 0x8C, 0xFFFFFFFF);
            if (f.guest == 0x11AC60)
            {
                const uint32_t offsets = self + 0x900;
                const uint32_t regular[] = {8, 58, 108, 158, 272, 208, 40};
                const uint32_t skin[] = {8, 42, 76, 110, 208, 144, 24};
                std::memcpy(&image[offsets], skinned ? skin : regular, sizeof(regular));
                c.integers = {self, 0x2A92D8 + 576, 0, i % 2, self + 0x940, i % 2, offsets};
            }
        }
        else throw std::runtime_error("unsupported packet function");
        cases.push_back(std::move(c));
    }
    std::memcpy(h.ram, image.data(), image.size());
    return cases;
}
