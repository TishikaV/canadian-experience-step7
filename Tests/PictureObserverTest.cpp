/**
 * @file PictureObserverTest.cpp
 * @author Tishika Vashisth
 */

#include <pch.h>
#include "gtest/gtest.h"
#include <Picture.h>
#include <PictureObserver.h>

class PictureObserverMock : public PictureObserver
{
public:
    PictureObserverMock() : PictureObserver() {}

    bool mUpdated = false;

    std::shared_ptr<Picture> GetObserverPicture() { return GetPicture(); }
    void SetObserverPicture(std::shared_ptr<Picture> picture) { SetPicture(picture); }

    void UpdateObserver() override { mUpdated = true; }
};

TEST(PictureObserverTest, Construct)
{
    PictureObserverMock observer;
}

TEST(PictureObserverTest, OneObserver)
{
    auto picture = std::make_shared<Picture>();
    PictureObserverMock observer;

    observer.SetObserverPicture(picture);
    picture->UpdateObservers();

    ASSERT_TRUE(observer.mUpdated);
}

TEST(PictureObserverTest, GetPicture)
{
    auto picture = std::make_shared<Picture>();
    PictureObserverMock observer;

    observer.SetObserverPicture(picture);

    ASSERT_EQ(picture, observer.GetObserverPicture());
}

TEST(PictureObserverTest, TwoObservers)
{
    auto picture = std::make_shared<Picture>();
    PictureObserverMock observer1;
    PictureObserverMock observer2;

    observer1.SetObserverPicture(picture);
    observer2.SetObserverPicture(picture);

    picture->UpdateObservers();

    ASSERT_TRUE(observer1.mUpdated);
    ASSERT_TRUE(observer2.mUpdated);
}

TEST(PictureObserverTest, ObserverDestroyed)
{
    auto picture = std::make_shared<Picture>();
    PictureObserverMock observer1;

    observer1.SetObserverPicture(picture);

    {
        PictureObserverMock observer2;
        observer2.SetObserverPicture(picture);
    }

    picture->UpdateObservers();

    ASSERT_TRUE(observer1.mUpdated);
}
