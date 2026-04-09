/**
 * @file ActorTest.cpp
 * @author Tishika Vashisth
 */

#include <pch.h>
#include "gtest/gtest.h"

#include <Actor.h>
#include <Picture.h>

TEST(ActorTest, Constructor)
{
    Actor actor(L"Harold");
    ASSERT_EQ(std::wstring(L"Harold"), actor.GetName());
}

TEST(ActorTest, Enabled)
{
    Actor actor(L"Harold");

    ASSERT_TRUE(actor.IsEnabled());

    actor.SetEnabled(false);
    ASSERT_FALSE(actor.IsEnabled());

    actor.SetEnabled(true);
    ASSERT_TRUE(actor.IsEnabled());
}

TEST(ActorTest, Clickable)
{
    Actor actor(L"Harold");

    ASSERT_TRUE(actor.IsClickable());

    actor.SetClickable(false);
    ASSERT_FALSE(actor.IsClickable());

    actor.SetClickable(true);
    ASSERT_TRUE(actor.IsClickable());
}

TEST(ActorTest, Position)
{
    Actor actor(L"Harold");

    ASSERT_EQ(0, actor.GetPosition().x);
    ASSERT_EQ(0, actor.GetPosition().y);

    actor.SetPosition(wxPoint(123, 456));
    ASSERT_EQ(123, actor.GetPosition().x);
    ASSERT_EQ(456, actor.GetPosition().y);
}

TEST(ActorTest, Animation)
{
    auto picture = std::make_shared<Picture>();

    auto actor = std::make_shared<Actor>(L"Actor");
    picture->AddActor(actor);

    auto channel = actor->GetPositionChannel();

    picture->SetAnimationTime(0);
    actor->SetPosition(wxPoint(1234, 9833));

    ASSERT_FALSE(channel->IsValid());

    actor->GetKeyframe();
    ASSERT_EQ(1234, actor->GetPosition().x);
    ASSERT_EQ(9833, actor->GetPosition().y);

    picture->SetAnimationTime(1.5);
    actor->SetPosition(wxPoint(101, 655));
    actor->SetKeyframe();

    actor->SetPosition(wxPoint(1234, 9833));
    ASSERT_EQ(1234, actor->GetPosition().x);
    ASSERT_EQ(9833, actor->GetPosition().y);

    picture->SetAnimationTime(0);
    ASSERT_EQ(101, actor->GetPosition().x);
    ASSERT_EQ(655, actor->GetPosition().y);

    actor->SetPosition(wxPoint(1234, 9833));
    picture->SetAnimationTime(1.5);
    ASSERT_EQ(101, actor->GetPosition().x);
    ASSERT_EQ(655, actor->GetPosition().y);

    picture->SetAnimationTime(3);
    ASSERT_EQ(101, actor->GetPosition().x);
    ASSERT_EQ(655, actor->GetPosition().y);

    picture->SetAnimationTime(3.0);
    actor->SetPosition(wxPoint(400, 500));
    actor->SetKeyframe();

    picture->SetAnimationTime(0);
    ASSERT_EQ(101, actor->GetPosition().x);
    ASSERT_EQ(655, actor->GetPosition().y);

    picture->SetAnimationTime(1.5);
    ASSERT_EQ(101, actor->GetPosition().x);
    ASSERT_EQ(655, actor->GetPosition().y);

    picture->SetAnimationTime(3.0);
    ASSERT_EQ(400, actor->GetPosition().x);
    ASSERT_EQ(500, actor->GetPosition().y);

    picture->SetAnimationTime(4);
    ASSERT_EQ(400, actor->GetPosition().x);
    ASSERT_EQ(500, actor->GetPosition().y);

    picture->SetAnimationTime(2.25);
    ASSERT_EQ((101 + 400) / 2, actor->GetPosition().x);
    ASSERT_EQ((655 + 500) / 2, actor->GetPosition().y);
}
