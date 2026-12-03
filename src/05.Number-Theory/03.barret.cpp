struct Barrett {
    using u64 = uint64_t;
    using u128 = __uint128_t;

    u64 mod;
    u128 im;

    explicit Barrett(u64 m) : mod(m), im((u128(1) << 64) / m) {
        assert(m > 0);
    }

    // Требует: 0 <= x < 2^64.
    // Для x = a*b с a,b < mod это безопасно при mod <= 2^32.
    u64 reduce(u128 x) const {
        u64 q = (u64)((x * im) >> 64);
        u64 r = (u64)(x - (u128)q * mod);
        return r >= mod ? r - mod : r;
    }
};