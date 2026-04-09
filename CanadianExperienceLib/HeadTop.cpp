/**
 * @file HeadTop.cpp
 * @author Tishika Vashisth
 */

#include "pch.h"

#include "Actor.h"
#include "HeadTop.h"
#include "Timeline.h"

using namespace std;

HeadTop::HeadTop(const std::wstring& name, const std::wstring& filename) :
    ImageDrawable(name, filename)
{
}

/**
 * Transform a point from bitmap coordinates to screen coordinates.
 * @param p Point on the image bitmap
 * @return Transformed point on screen
 */
wxPoint HeadTop::TransformPoint(wxPoint p)
{
    p = p - GetCenter();
    return RotatePoint(p, mPlacedRotation) + mPlacedPosition;
}

/**
 * Draw the head image and facial features.
 * @param graphics Graphics context to draw on
 */
void HeadTop::Draw(const shared_ptr<wxGraphicsContext>& graphics)
{
    ImageDrawable::Draw(graphics);

    auto e1 = TransformPoint(mLeftEye);
    auto e2 = TransformPoint(mRightEye);
    auto b11 = TransformPoint(mLeftBrow1);
    auto b12 = TransformPoint(mLeftBrow2);
    auto b21 = TransformPoint(mRightBrow1);
    auto b22 = TransformPoint(mRightBrow2);

    wxPen eyebrowPen(*wxBLACK, mEyebrowWidth);
    graphics->SetPen(eyebrowPen);
    graphics->StrokeLine(b11.x, b11.y, b12.x, b12.y);
    graphics->StrokeLine(b21.x, b21.y, b22.x, b22.y);

    wxBrush eyeBrush(*wxBLACK);
    graphics->SetBrush(eyeBrush);

    graphics->PushState();
    graphics->Translate(e1.x, e1.y);
    graphics->Rotate(-mPlacedRotation);
    graphics->DrawEllipse(-mEyeWidth / 2, -mEyeHeight / 2, mEyeWidth, mEyeHeight);
    graphics->PopState();

    graphics->PushState();
    graphics->Translate(e2.x, e2.y);
    graphics->Rotate(-mPlacedRotation);
    graphics->DrawEllipse(-mEyeWidth / 2, -mEyeHeight / 2, mEyeWidth, mEyeHeight);
    graphics->PopState();
}

/**
 * Add both head channels to the timeline.
 * @param timeline Timeline to add to
 */
void HeadTop::SetTimeline(Timeline *timeline)
{
    Drawable::SetTimeline(timeline);
    mPositionChannel.SetName(GetActor()->GetName() + L":" + GetName() + L":position");
    timeline->AddChannel(&mPositionChannel);
}

/**
 * Set keyframes for the head angle and position.
 */
void HeadTop::SetKeyframe()
{
    Drawable::SetKeyframe();
    mPositionChannel.SetKeyframe(GetPosition());
}

/**
 * Get keyframes for the head angle and position.
 */
void HeadTop::GetKeyframe()
{
    Drawable::GetKeyframe();
    if (mPositionChannel.IsValid())
    {
        SetPosition(mPositionChannel.GetPoint());
    }
}

/**
 * Delete the current head keyframe if present.
 */
void HeadTop::DeleteKeyframe()
{
    Drawable::DeleteKeyframe();
    mPositionChannel.DeleteKeyframe();
}
