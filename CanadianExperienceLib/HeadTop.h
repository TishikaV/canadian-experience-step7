/**
 * @file HeadTop.h
 * @author Tishika Vashisth
 *
 * Special drawable for the top of a character head.
 */

#ifndef CANADIANEXPERIENCE_HEADTOP_H
#define CANADIANEXPERIENCE_HEADTOP_H

#include "AnimChannelPoint.h"
#include "ImageDrawable.h"

/**
 * Special drawable for the top of a character head.
 */
class HeadTop : public ImageDrawable
{
private:
    /// Left eye center in bitmap coordinates
    wxPoint mLeftEye = wxPoint(33, 57);

    /// Right eye center in bitmap coordinates
    wxPoint mRightEye = wxPoint(76, 57);

    /// Left eyebrow start
    wxPoint mLeftBrow1 = wxPoint(20, 38);

    /// Left eyebrow end
    wxPoint mLeftBrow2 = wxPoint(41, 32);

    /// Right eyebrow start
    wxPoint mRightBrow1 = wxPoint(64, 32);

    /// Right eyebrow end
    wxPoint mRightBrow2 = wxPoint(84, 38);

    /// Eye width
    float mEyeWidth = 15.0f;

    /// Eye height
    float mEyeHeight = 20.0f;

    /// Eyebrow line width
    int mEyebrowWidth = 2;

    /// Animation channel for the head position
    AnimChannelPoint mPositionChannel;

    wxPoint TransformPoint(wxPoint p);

public:
    HeadTop(const std::wstring& name, const std::wstring& filename);

    void Draw(const std::shared_ptr<wxGraphicsContext>& graphics) override;
    bool IsMovable() override { return true; }
    void SetTimeline(Timeline *timeline) override;
    void SetKeyframe() override;
    void GetKeyframe() override;
    void DeleteKeyframe() override;

    void SetLeftEye(wxPoint p) { mLeftEye = p; }
    void SetRightEye(wxPoint p) { mRightEye = p; }
    void SetLeftBrow(wxPoint p1, wxPoint p2) { mLeftBrow1 = p1; mLeftBrow2 = p2; }
    void SetRightBrow(wxPoint p1, wxPoint p2) { mRightBrow1 = p1; mRightBrow2 = p2; }
    void SetEyeSize(float width, float height) { mEyeWidth = width; mEyeHeight = height; }
    void SetEyebrowWidth(int width) { mEyebrowWidth = width; }
};

#endif //CANADIANEXPERIENCE_HEADTOP_H
