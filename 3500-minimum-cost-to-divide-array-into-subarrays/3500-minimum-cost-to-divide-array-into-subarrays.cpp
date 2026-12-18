using u32 = uint32_t;
using u64 = uint64_t;
struct Solution
{
    struct Line
    {
        u64 m, b;
    };
    inline static Line hull[1002];
    [[gnu::target("arch=skylake"), gnu::flatten, gnu::no_sanitize_address]]
    static u64 minimumCost(
        std::vector<int>& nums_,
        std::vector<int>& cost_,
        u64 k) noexcept
    {
        u32 n = nums_.size() & ~u32{};
        auto nums = reinterpret_cast<u32*>(&*nums_.begin());
        auto cost = reinterpret_cast<u32*>(&*cost_.begin());
        u32 sc = 0;
        for (u32 i = 0; i != n; ++i) sc += cost[i];
        auto head = hull + 1, tail = head;
        u32 se = 0;
        *head = {sc, 0};
        for (u32 i = 0; i != n;)
        {
            u32 x = se + nums[i], m = sc - cost[i];
            auto first = head[0], next = head[1];
            auto p = tail[-1], q = tail[0];
            u64 intercept = first.b + x * (first.m - m) + k * first.m;
            bool many = head < tail;
            bool advance =
                many & (next.b - first.b <= (x + k) * (first.m - next.m));
            bool pop = many & ((intercept - q.b) * (p.m - q.m) <
                               (q.b - p.b) * (q.m - m));
            bool push = !(advance | pop);
            tail[1] = {m, intercept};
            head += advance;
            tail += push - pop;
            se += nums[i] * push;
            sc -= cost[i] * push;
            i += push;
        }
        return tail->b;
    }
};