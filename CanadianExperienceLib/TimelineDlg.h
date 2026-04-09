/**
 * @file TimelineDlg.h
 * @author Tishika Vashisth
 */

#ifndef CANADIANEXPERIENCE_TIMELINEDLG_H
#define CANADIANEXPERIENCE_TIMELINEDLG_H

#include <wx/dialog.h>

class Timeline;

/**
 * Timeline dialog box
 */
class TimelineDlg final : public wxDialog
{
private:
    /// Timeline we are editing
    Timeline *mTimeline;

    /// Number of frames in the animation
    int mNumberOfFrames;

    /// Frame rate in the animation
    int mFrameRate;

    void OnOK(wxCommandEvent& event);

public:
    TimelineDlg(wxWindow* parent, Timeline* timeline);
};

#endif //CANADIANEXPERIENCE_TIMELINEDLG_H
