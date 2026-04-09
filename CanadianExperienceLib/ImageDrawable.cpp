/**
 * @file ImageDrawable.cpp
 * @author Tishika Vashisth
 */

#include "pch.h"

#include "ImageDrawable.h"

using namespace std;

ImageDrawable::ImageDrawable(const std::wstring& name, const std::wstring& filename) :
    Drawable(name)
{
    mImage = std::make_unique<wxImage>(filename, wxBITMAP_TYPE_ANY);
}

/**
 * Draw the image drawable
 * @param graphics Graphics context to draw on
 */
void ImageDrawable::Draw(const shared_ptr<wxGraphicsContext>& graphics)
{
    if(mBitmap.IsNull())
    {
        mBitmap = graphics->CreateBitmapFromImage(*mImage);
    }

    graphics->PushState();
    graphics->Translate(mPlacedPosition.x, mPlacedPosition.y);
    graphics->Rotate(-mPlacedRotation);
    graphics->DrawBitmap(mBitmap, -mCenter.x, -mCenter.y,
            mImage->GetWidth(), mImage->GetHeight());
    graphics->PopState();
}

bool ImageDrawable::HitTest(wxPoint pos)
{
    double x = pos.x;
    double y = pos.y;

    x -= mPlacedPosition.x;
    y -= mPlacedPosition.y;

    double sn = sin(mPlacedRotation);
    double cs = cos(mPlacedRotation);

    double x1 = cs * x - sn * y;
    double y1 = sn * x + cs * y;

    x = x1 + mCenter.x;
    y = y1 + mCenter.y;

    double wid = mImage->GetWidth();
    double hit = mImage->GetHeight();

    if (x < 0 || y < 0 || x >= wid || y >= hit)
    {
        return false;
    }

    return !mImage->IsTransparent((int)x, (int)y);
}
