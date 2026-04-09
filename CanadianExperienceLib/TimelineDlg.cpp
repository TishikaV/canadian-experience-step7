/**
 * @file TimelineDlg.cpp
 * @author Tishika Vashisth
 */

#include "pch.h"

#include <wx/valnum.h>
#include <wx/xrc/xmlres.h>
#include <wx/xrc/xh_text.h>
#include <wx/textctrl.h>

#include "Timeline.h"
#include "TimelineDlg.h"

/**
 * Constructor
 * @param parent The parent window we will center in
 * @param timeline Pointer to the timeline we are editing
 */
TimelineDlg::TimelineDlg(wxWindow* parent, Timeline* timeline) : mTimeline(timeline)
{
    wxXmlResource::Get()->LoadDialog(this, parent, L"TimelineDlg");

    mNumberOfFrames = timeline->GetNumFrames();
    mFrameRate = timeline->GetFrameRate();

    auto numFramesCtrl = XRCCTRL(*this, "TimelineDlgNumFrames", wxTextCtrl);
    wxIntegerValidator<int> numFramesValidator(&mNumberOfFrames);
    numFramesValidator.SetRange(1, 10000);
    numFramesCtrl->SetValidator(numFramesValidator);

    auto frameRateCtrl = XRCCTRL(*this, "TimelineDlgFrameRate", wxTextCtrl);
    wxIntegerValidator<int> frameRateValidator(&mFrameRate);
    frameRateValidator.SetRange(1, 60);
    frameRateCtrl->SetValidator(frameRateValidator);

    TransferDataToWindow();

    Bind(wxEVT_BUTTON, &TimelineDlg::OnOK, this, wxID_OK);
}

/**
 * Handle an OK button press
 * @param event Button event
 */
void TimelineDlg::OnOK(wxCommandEvent& event)
{
    if (!Validate() || !TransferDataFromWindow())
    {
        return;
    }

    mTimeline->SetNumFrames(mNumberOfFrames);
    mTimeline->SetFrameRate(mFrameRate);

    if (mTimeline->GetCurrentTime() > mTimeline->GetDuration())
    {
        mTimeline->SetCurrentTime(mTimeline->GetDuration());
    }

    EndModal(wxID_OK);
}
