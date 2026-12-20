#include "model.hpp"
#include <gtest/gtest.h>

TEST(Model, LinearStep) {
    EXPECT_DOUBLE_EQ(linear(10, 4, 0.8, 0.5), 10);
}
TEST(Model, Cooling) {
    EXPECT_DOUBLE_EQ(linear(20, 0, 0.9, 0.5), 18);
}
TEST(Model, NegativeInput) {
    EXPECT_DOUBLE_EQ(linear(10, -2, 1, 0.5), 9);
}
TEST(Model, PreviousTemperatureSquared) {
    EXPECT_DOUBLE_EQ(nonlinear(10, -3, 0, 0, 1, 0.5, 0, 0), 5.5);
}
TEST(Model, PreviousInputInRadians) {
    EXPECT_NEAR(nonlinear(0, 0, 0, 1.5707963267948966, 0, 0, 0, 2), 2, 1e-12);
}
TEST(Model, CurrentHeating) {
    EXPECT_DOUBLE_EQ(nonlinear(0, 0, 4, 0, 0, 0, 0.5, 0), 2);
}
TEST(Model, NoSteps) {
    const auto v = simulate(12, {});
    ASSERT_EQ(v.size(), 1u);
    EXPECT_DOUBLE_EQ(v[0].linearY, 12);
    EXPECT_DOUBLE_EQ(v[0].nonlinearY, 12);
}
TEST(Model, FirstStep) {
    const auto v = simulate(20, {6});
    ASSERT_EQ(v.size(), 2u);
    EXPECT_NEAR(v[1].linearY, 21, 1e-10);
    EXPECT_NEAR(v[1].nonlinearY, 20.6, 1e-10);
}
TEST(Model, ChangingInputAndDelay) {
    // На втором шаге нагрев уже нулевой, но в синусе ещё стоит 6.
    const auto v = simulate(20, {6, 0});
    ASSERT_EQ(v.size(), 3u);
    EXPECT_NEAR(v[2].linearY, 18.9, 1e-10);
    EXPECT_NEAR(v[2].nonlinearY, 18.014263025810486, 1e-10);
}
