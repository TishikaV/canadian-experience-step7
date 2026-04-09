/**
 * @file PolyDrawable.cpp
 * @author Tishika Vashisth
 */

#include "pch.h"

#include "PolyDrawable.h"

using namespace std;

/**
 * Constructor
 * @param name The drawable name
 */
PolyDrawable::PolyDrawable(const std::wstring& name) : Drawable(name)
{
}

/**
 * Draw our polygon.
 * @param graphics The graphics context to draw on
 */
void PolyDrawable::Draw(const shared_ptr<wxGraphicsContext>& graphics)
{
    if(!mPoints.empty())
    {
        mPath = graphics->CreatePath();
        mPath.MoveToPoint(RotatePoint(mPoints[0], mPlacedRotation) + mPlacedPosition);
        for (size_t i = 1; i < mPoints.size(); i++)
        {
            mPath.AddLineToPoint(RotatePoint(mPoints[i], mPlacedRotation) + mPlacedPosition);
        }
        mPath.CloseSubpath();

        wxBrush brush(mColor);
        graphics->SetBrush(brush);
        graphics->FillPath(mPath);
    }
}

/**
 * Test to see if we have been clicked on by the mouse
 * @param pos Position to test
 * @return true if clicked on
 */
bool PolyDrawable::HitTest(wxPoint pos)
{
    if (mPoints.empty())
    {
        return false;
    }

    std::vector<wxPoint> points;
    for (auto point : mPoints)
    {
        points.push_back(RotatePoint(point, mPlacedRotation) + mPlacedPosition);
    }

    bool inside = false;
    size_t j = points.size() - 1;
    for (size_t i = 0; i < points.size(); i++)
    {
        auto yi = points[i].y;
        auto yj = points[j].y;
        auto xi = points[i].x;
        auto xj = points[j].x;

        auto intersects = ((yi > pos.y) != (yj > pos.y)) &&
                (pos.x < (xj - xi) * (pos.y - yi) / double(yj - yi) + xi);
        if (intersects)
        {
            inside = !inside;
        }

        j = i;
    }

    return inside;
}

/**
 * Add a point to the drawable polygon
 * @param point Point to add
 */
void PolyDrawable::AddPoint(wxPoint point)
{
    mPoints.push_back(point);
}
