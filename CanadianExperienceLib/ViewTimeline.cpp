/**
 * @file ViewTimeline.cpp
 * @author Charles B. Owen
 * @author Tishika Vashisth
 */

#include "pch.h"

#include <wx/dcbuffer.h>
#include <wx/graphics.h>
#include <wx/xrc/xmlres.h>

#include <sstream>

#include "Actor.h"
#include "Picture.h"
#include "Timeline.h"
#include "TimelineDlg.h"
#include "ViewTimeline.h"

/// Y location for the top of a tick mark
const int TickTop = 15;

/// The spacing between ticks in the timeline
const int TickSpacing = 4;

/// The length of a short tick mark
const int TickShort = 10;

/// The length of a long tick mark
const int TickLong = 20;

/// Size of the tick mark labels
const int TickFontSize = 15;

/// Space to the left of the scale
const int BorderLeft = 10;

/// Space to the right of the scale
const int BorderRight = 10;

/// Filename for the pointer image
const std::wstring PointerImageFile = L"/pointer.png";

/**
 * Constructor
 * @param parent The main wxFrame object
 * @param imagesDir Directory containing the program images
 */
ViewTimeline::ViewTimeline(wxFrame* parent, const std::wstring& imagesDir) :
    wxScrolledCanvas(parent,
            wxID_ANY,
            wxDefaultPosition,
            wxSize(100, Height),
            wxBORDER_SIMPLE)
{
    SetBackgroundStyle(wxBG_STYLE_PAINT);

    mPointerImage = std::make_unique<wxImage>(imagesDir + PointerImageFile, wxBITMAP_TYPE_ANY);

    Bind(wxEVT_PAINT, &ViewTimeline::OnPaint, this);
    Bind(wxEVT_LEFT_DOWN, &ViewTimeline::OnLeftDown, this);
    Bind(wxEVT_LEFT_UP, &ViewTimeline::OnLeftUp, this);
    Bind(wxEVT_MOTION, &ViewTimeline::OnMouseMove, this);

    parent->Bind(wxEVT_COMMAND_MENU_SELECTED,
                 &ViewTimeline::OnEditTimelineProperties, this,
                 XRCID("EditTimelineProperties"));
    parent->Bind(wxEVT_COMMAND_MENU_SELECTED,
                 &ViewTimeline::OnEditSetKeyframe, this,
                 XRCID("EditSetKeyframe"));
    parent->Bind(wxEVT_COMMAND_MENU_SELECTED,
                 &ViewTimeline::OnEditDeleteKeyframe, this,
                 XRCID("EditDeleteKeyframe"));
}


/**
 * Paint event, draws the window.
 * @param event Paint event object
 */
void ViewTimeline::OnPaint(wxPaintEvent& event)
{
    wxAutoBufferedPaintDC dc(this);
    DoPrepareDC(dc);

    wxBrush background(*wxWHITE);
    dc.SetBackground(background);
    dc.Clear();

    auto graphics = std::shared_ptr<wxGraphicsContext>(wxGraphicsContext::Create(dc));
    if(graphics == nullptr)
    {
        return;
    }

    if (mPointerBitmap.IsNull() && mPointerImage != nullptr)
    {
        mPointerBitmap = graphics->CreateBitmapFromImage(*mPointerImage);
    }

    auto timeline = GetPicture()->GetTimeline();
    int width = timeline->GetNumFrames() * TickSpacing + BorderLeft + BorderRight;
    SetVirtualSize(width, Height);
    SetScrollRate(1, 0);

    wxPen pen(*wxBLACK, 1);
    graphics->SetPen(pen);

    wxFont font(wxSize(0, TickFontSize),
            wxFONTFAMILY_SWISS,
            wxFONTSTYLE_NORMAL,
            wxFONTWEIGHT_NORMAL);
    graphics->SetFont(font, *wxBLACK);

    for (int tickNum = 0; tickNum < timeline->GetNumFrames(); tickNum++)
    {
        int x = BorderLeft + tickNum * TickSpacing;
        bool onSecond = (tickNum % timeline->GetFrameRate()) == 0;
        int tickLength = onSecond ? TickLong : TickShort;

        graphics->StrokeLine(x, TickTop, x, TickTop + tickLength);

        if (onSecond)
        {
            std::wstringstream str;
            str << tickNum / timeline->GetFrameRate();
            std::wstring wstr = str.str();
            double w, h;
            graphics->GetTextExtent(wstr, &w, &h);
            graphics->DrawText(wstr, x - w / 2, TickTop + tickLength + 2);
        }
    }

    if (mPointerImage != nullptr && !mPointerBitmap.IsNull())
    {
        int pointerX = static_cast<int>(timeline->GetCurrentTime() *
                timeline->GetFrameRate() * TickSpacing + BorderLeft);
        graphics->DrawBitmap(mPointerBitmap,
                pointerX - mPointerImage->GetWidth() / 2,
                TickTop,
                mPointerImage->GetWidth(),
                mPointerImage->GetHeight());
    }
}

/**
 * Handle the left mouse button down event
 * @param event
 */
void ViewTimeline::OnLeftDown(wxMouseEvent &event)
{
    auto click = CalcUnscrolledPosition(event.GetPosition());
    int x = click.x;

    Timeline *timeline = GetPicture()->GetTimeline();
    int pointerX = static_cast<int>(timeline->GetCurrentTime() *
            timeline->GetFrameRate() * TickSpacing + BorderLeft);

    mMovingPointer = mPointerImage != nullptr &&
            x >= pointerX - mPointerImage->GetWidth() / 2 &&
            x <= pointerX + mPointerImage->GetWidth() / 2;
}

/**
* Handle the left mouse button up event
* @param event
*/
void ViewTimeline::OnLeftUp(wxMouseEvent &event)
{
    OnMouseMove(event);
    mMovingPointer = false;
}

/**
* Handle the mouse move event
* @param event
*/
void ViewTimeline::OnMouseMove(wxMouseEvent &event)
{
    auto click = CalcUnscrolledPosition(event.GetPosition());

    if (event.LeftIsDown() && mMovingPointer)
    {
        auto timeline = GetPicture()->GetTimeline();
        double time = double(click.x - BorderLeft) /
                double(timeline->GetFrameRate() * TickSpacing);
        time = std::max(0.0, std::min(time, timeline->GetDuration()));
        GetPicture()->SetAnimationTime(time);
    }
    else if (!event.LeftIsDown())
    {
        mMovingPointer = false;
    }
}

/**
 * Handle an Edit>Timeline Properties... menu option
 * @param event The menu event
 */
void ViewTimeline::OnEditTimelineProperties(wxCommandEvent& event)
{
    TimelineDlg dlg(this->GetParent(), GetPicture()->GetTimeline());
    if(dlg.ShowModal() == wxID_OK)
    {
        GetPicture()->SetAnimationTime(GetPicture()->GetTimeline()->GetCurrentTime());
    }
}

/**
 * Handle setting keyframes for all actors.
 * @param event The menu event
 */
void ViewTimeline::OnEditSetKeyframe(wxCommandEvent& event)
{
    auto picture = GetPicture();
    for (auto actor : *picture)
    {
        actor->SetKeyframe();
    }

    picture->SetAnimationTime(picture->GetTimeline()->GetCurrentTime());
}

/**
 * Handle deleting keyframes for all actors.
 * @param event The menu event
 */
void ViewTimeline::OnEditDeleteKeyframe(wxCommandEvent& event)
{
    auto picture = GetPicture();
    for (auto actor : *picture)
    {
        actor->DeleteKeyframe();
    }

    picture->SetAnimationTime(picture->GetTimeline()->GetCurrentTime());
}

/**
 * Force an update of this window when the picture changes.
 */
void ViewTimeline::UpdateObserver()
{
    Refresh();
}
