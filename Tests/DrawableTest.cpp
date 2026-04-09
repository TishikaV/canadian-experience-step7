/**
 * @file DrawableTest.cpp
 * @author Tishika Vashisth
 */

#include <pch.h>
#include "gtest/gtest.h"
#include <Drawable.h>

class DrawableMock : public Drawable
{
public:
    DrawableMock(const std::wstring& name) : Drawable(name) {}

    void Draw(const std::shared_ptr<wxGraphicsContext>& graphics) override {}
    bool HitTest(wxPoint pos) override { return false; }
};

TEST(DrawableTest, Constructor)
{
    DrawableMock drawable(L"Jim");
    ASSERT_EQ(std::wstring(L"Jim"), drawable.GetName());
}

TEST(DrawableTest, Position)
{
    DrawableMock drawable(L"Jim");

    ASSERT_EQ(0, drawable.GetPosition().x);
    ASSERT_EQ(0, drawable.GetPosition().y);

    drawable.SetPosition(wxPoint(12, 34));
    ASSERT_EQ(12, drawable.GetPosition().x);
    ASSERT_EQ(34, drawable.GetPosition().y);
}

TEST(DrawableTest, Rotation)
{
    DrawableMock drawable(L"Jim");

    ASSERT_NEAR(0.0, drawable.GetRotation(), 0.00001);

    drawable.SetRotation(1.23);
    ASSERT_NEAR(1.23, drawable.GetRotation(), 0.00001);
}
