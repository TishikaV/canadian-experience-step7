/**
 * @file MainFrame.cpp
 * @author Charles B. Owen
 * @author Tishika Vashisth
 */
#include "pch.h"

#include <wx/dialog.h>
#include <wx/sizer.h>
#include <wx/stdpaths.h>
#include <wx/xrc/xmlres.h>

#include "MainFrame.h"
#include "PictureFactory.h"
#include "Picture.h"
#include "ViewEdit.h"
#include "ViewTimeline.h"

/// Directory within the resources that contains the images.
const std::wstring ImagesDirectory = L"/images";

/**
 * Constructor
 */
MainFrame::MainFrame()
{

}



/**
 * Initialize the MainFrame window.
 */
void MainFrame::Initialize()
{
    wxXmlResource::Get()->LoadFrame(this, nullptr, L"MainFrame");

#ifdef WIN32
    // This sets the frame icon on Windows systems
    SetIcon(wxIcon(L"mainframe", wxBITMAP_TYPE_ICO_RESOURCE));
#endif

    wxStandardPaths& standardPaths = wxStandardPaths::Get();
    auto imagesDir = standardPaths.GetResourcesDir().ToStdWstring() + ImagesDirectory;

    //
    // Create the picture
    //
    PictureFactory factory;
    mPicture = factory.Create(imagesDir);

    mViewEdit = new ViewEdit(this);
    mViewTimeline = new ViewTimeline(this, imagesDir);

    auto sizer = new wxBoxSizer(wxVERTICAL);
    sizer->Add(mViewEdit, 1, wxEXPAND | wxALL);
    sizer->Add(mViewTimeline, 0, wxEXPAND | wxALL);
    SetSizer(sizer);
    Layout();

    Bind(wxEVT_MENU, &MainFrame::OnExit, this, wxID_EXIT);
    Bind(wxEVT_MENU, &MainFrame::OnAbout, this, wxID_ABOUT);

    // Tell the views about the picture
    mViewEdit->SetPicture(mPicture);
    mViewTimeline->SetPicture(mPicture);
}

void MainFrame::OnExit(wxCommandEvent& event)
{
    Close(true);
}

void MainFrame::OnAbout(wxCommandEvent& event)
{
    wxDialog aboutDlg;
    wxXmlResource::Get()->LoadDialog(&aboutDlg, this, L"AboutDialog");
    aboutDlg.ShowModal();
}
