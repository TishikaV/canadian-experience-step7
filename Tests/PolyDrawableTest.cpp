/**
 * @file PolyDrawableTest.cpp
 * @author Tishika Vashisth
 */

#include <pch.h>
#include "gtest/gtest.h"

#include <Actor.h>
#include <Picture.h>
#include <PolyDrawable.h>

TEST(PolyDrawableTest, Constructor)
{
    PolyDrawable drawable(L"Polygon");
    ASSERT_EQ(std::wstring(L"Polygon"), drawable.GetName());
}

TEST(PolyDrawableTest, Color)
{
    PolyDrawable drawable(L"Polygon");

    ASSERT_EQ(*wxBLACK, drawable.GetColor());

    wxColour color(10, 20, 30);
    drawable.SetColor(color);
    ASSERT_EQ(color, drawable.GetColor());
}

TEST(PolyDrawableTest, HitTest)
{
    wxBitmap bitmap(1000, 1000);
    wxMemoryDC dc(bitmap);

    auto graphics = std::shared_ptr<wxGraphicsContext>(wxGraphicsContext::Create(dc));

    auto actor = std::make_shared<Actor>(L"Square");
    actor->SetPosition(wxPoint(100, 500));

    auto poly1 = std::make_shared<PolyDrawable>(L"Polygon");
    poly1->SetPosition(wxPoint(100, 100));
    poly1->SetRotation(M_PI / 2);
    poly1->AddPoint(wxPoint(0, 0));
    poly1->AddPoint(wxPoint(100, 0));
    poly1->AddPoint(wxPoint(100, 100));
    poly1->AddPoint(wxPoint(0, 100));

    actor->AddDrawable(poly1);
    actor->SetRoot(poly1);

    actor->Draw(graphics);

    ASSERT_TRUE(poly1->HitTest(wxPoint(210, 590)));
    ASSERT_FALSE(poly1->HitTest(wxPoint(190, 590)));
    ASSERT_FALSE(poly1->HitTest(wxPoint(210, 610)));
    ASSERT_FALSE(poly1->HitTest(wxPoint(310, 590)));
    ASSERT_FALSE(poly1->HitTest(wxPoint(210, 490)));
}

TEST(PolyDrawableTest, Animation)
{
    auto picture = std::make_shared<Picture>();
    auto actor = std::make_shared<Actor>(L"Actor");
    auto drawable = std::make_shared<PolyDrawable>(L"Drawable");

    actor->AddDrawable(drawable);
    actor->SetRoot(drawable);
    picture->AddActor(actor);

    auto channel = drawable->GetAngleChannel();

    picture->SetAnimationTime(0);
    drawable->SetRotation(0.3);

    ASSERT_FALSE(channel->IsValid());

    drawable->GetKeyframe();
    ASSERT_NEAR(0.3, drawable->GetRotation(), 0.0001);

    picture->SetAnimationTime(1.0);
    drawable->SetRotation(2.7);
    drawable->SetKeyframe();

    drawable->SetRotation(0.3);
    picture->SetAnimationTime(0);
    ASSERT_NEAR(2.7, drawable->GetRotation(), 0.0001);

    picture->SetAnimationTime(3.5);
    drawable->SetRotation(-1.8);
    drawable->SetKeyframe();

    picture->SetAnimationTime(2.25);
    ASSERT_NEAR((2.7 + -1.8) / 2, drawable->GetRotation(), 0.0001);

    picture->SetAnimationTime(2.0);
    ASSERT_NEAR(2.7 + 0.4 * (-1.8 - 2.7), drawable->GetRotation(), 0.0001);
}
