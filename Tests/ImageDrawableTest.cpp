/**
 * @file ImageDrawableTest.cpp
 * @author Tishika Vashisth
 */

#include <pch.h>
#include "gtest/gtest.h"

#include <filesystem>

#include <ImageDrawable.h>

TEST(ImageDrawableTest, Center)
{
    namespace fs = std::filesystem;

    auto imagePath = fs::absolute(fs::path(__FILE__)).parent_path().parent_path() / "resources" / "images" / "harold_shirt.png";

    ImageDrawable imageDrawable(L"Shirt", imagePath.wstring());

    ASSERT_EQ(L"Shirt", imageDrawable.GetName());

    ASSERT_EQ(0, imageDrawable.GetCenter().x);
    ASSERT_EQ(0, imageDrawable.GetCenter().y);

    imageDrawable.SetCenter(wxPoint(234, 569));
    ASSERT_EQ(234, imageDrawable.GetCenter().x);
    ASSERT_EQ(569, imageDrawable.GetCenter().y);
}
