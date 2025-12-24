#include "ForwardList.h"
#include <gtest/gtest.h>

TEST(List, default_constr) {
    List<int> a;
    EXPECT_TRUE(a.empty());
    EXPECT_EQ(0, a.size());
}

TEST(List, SizeConstr) {
    List<int> a(5, 1);
    EXPECT_EQ(5, a.size());
    EXPECT_FALSE(a.empty());
}

TEST(List, CopyConstr) {
    List<int> a(5, 1);
    List<int> b(a);
    EXPECT_EQ(5, b.size());
    EXPECT_FALSE(b.empty());
    for (int i = 0; i < b.size(); i++) {
        EXPECT_EQ(b[i], a[i]);
    }
}

TEST(List, ConstrOperator) {
    List<int> a(5, 1);
    List<int> b;
    b = a;
    EXPECT_EQ(5, b.size());
    EXPECT_FALSE(b.empty());
    for (int i = 0; i < b.size(); i++) {
        EXPECT_EQ(b[i], a[i]);
    }
}

TEST(List, error) {
    List<int> a;
    a.push_front(1);
    a.push_front(2);
    a.push_front(3);
    ASSERT_ANY_THROW(a[5]);
}

TEST(List, push_front) {
    List<int> a;
    a.push_front(5);
    EXPECT_EQ(a[0], 5);
}

TEST(List, pop_front) {
    List<int> a;
    a.push_front(5);
    a.pop_front();
    EXPECT_TRUE(a.empty());
    EXPECT_EQ(0, a.size());
}

TEST(List, front) {
    List<int> a;
    a.push_front(3);
    EXPECT_EQ(a.front(), 3);
}

TEST(List, begin) {
    List<int> a;
    a.push_front(3);
    EXPECT_EQ(3, *a.begin());
}

TEST(List, end) {
    List<int> a;
    a.push_front(3);
    List<int>::Iterator b = a.end();
    List<int>::Iterator null(nullptr);
    EXPECT_EQ(null, b);
}

TEST(List, swap) {
    List<int> a;
    List<int> b;
    a.push_front(1);
    a.push_front(2);
    b.push_front(3);
    b.push_front(4);
    a.swap(b);
    EXPECT_EQ(a[0], 4);
    EXPECT_EQ(a[1], 3);
    EXPECT_EQ(b[0], 2);
    EXPECT_EQ(b[1], 1);
}

TEST(List, insert_after_it) {
    List<int> a;
    a.push_front(1);
    a.push_front(2);
    a.push_front(3);
    auto it = a.begin();
    a.insert_after_it(it, 5);
    EXPECT_EQ(a[0], 3);
    EXPECT_EQ(a[1], 5);
    EXPECT_EQ(a[2], 2);
}

TEST(List, erase_after_it) {
    List<int> a;
    a.push_front(1);
    a.push_front(2);
    a.push_front(3);
    auto it = a.begin();
    a.erase_after_it(it);
    EXPECT_EQ(a[0], 3);
    EXPECT_EQ(a[1], 1);
}

TEST(List, iterator_increment) {
    List<int> a;
    a.push_front(1);
    a.push_front(2);
    a.push_front(3);
    auto it = a.begin();
    it++;
    ++it;
    EXPECT_EQ(1, *it);
}

TEST(List, iterator_data) {
    List<int> a;
    a.push_front(1);
    a.push_front(2);
    a.push_front(3);
    auto it = a.begin();
    EXPECT_EQ(3, *(it.operator->()));
}

TEST(List, iterator_eq) {
    List<int> a;
    a.push_front(1);
    a.push_front(2);
    a.push_front(3);
    auto b = a.begin();
    auto c = a.begin();
    EXPECT_TRUE(b == c);
}

TEST(List, iterator_noteq) {
    List<int> a;
    a.push_front(1);
    a.push_front(2);
    a.push_front(3);
    auto b = a.begin();
    auto c = a.begin();
    c++;
    EXPECT_TRUE(b != c);
}


TEST(List, find_middle) {
    {
        List<int> a;
        auto result = a.find_middle();
        EXPECT_TRUE(result.empty());
    }

    {
        List<int> a;
        a.push_front(42);
        auto result = a.find_middle();
        EXPECT_EQ(result.size(), 1);
        EXPECT_EQ(result[0], 42);
    }

    {
        List<int> a;
        for (int i = 5; i >= 1; i--) {
            a.push_front(i);
        }
        auto result = a.find_middle();
        EXPECT_EQ(result.size(), 1);
        EXPECT_EQ(result[0], 3);
    }

    {
        List<int> a;
        for (int i = 6; i >= 1; i--) {
            a.push_front(i);
        }
        auto result = a.find_middle();
        EXPECT_EQ(result.size(), 2);
        EXPECT_EQ(result[0], 3);
        EXPECT_EQ(result[1], 4);
    }
}

TEST(StressTest, LargePushFront) {
    const int N = 100000;
    List<int> list;

    for (int i = 0; i < N; ++i) {
        list.push_front(i);
    }

    EXPECT_EQ(N, list.size());

    auto it = list.begin();
    EXPECT_EQ(N - 1, *it);
}

TEST(StressTest, LargePopFront) {
    const int N = 50000;
    List<int> list;

    for (int i = 0; i < N; ++i) {
        list.push_front(i);
    }

    for (int i = 0; i < N; ++i) {
        list.pop_front();
    }

    EXPECT_TRUE(list.empty());
    EXPECT_EQ(0, list.size());
}

TEST(StressTest, IteratorTraversal) {
    const int N = 100000;
    List<int> list;

    for (int i = N; i >= 1; --i) {
        list.push_front(i);
    }

    int count = 0;
    for (auto it = list.begin(); it != list.end(); ++it) {
        ++count;
        EXPECT_EQ(count, *it);
    }

    EXPECT_EQ(N, count);
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
