/**
 * @file FriendFactory.cpp
 * @author Tishika Vashisth
 */

#include "pch.h"

#include "FriendFactory.h"

#include "Actor.h"
#include "HeadTop.h"
#include "ImageDrawable.h"
#include "PolyDrawable.h"

using namespace std;

/**
 * Create a second character with a flappy head.
 * @param imagesDir Directory that contains the images for this application
 * @return Actor pointer
 */
shared_ptr<Actor> FriendFactory::Create(std::wstring imagesDir)
{
    auto actor = make_shared<Actor>(L"Friend");

    auto body = make_shared<PolyDrawable>(L"Body");
    body->SetColor(wxColour(227, 96, 82));
    body->SetPosition(wxPoint(0, -120));
    body->AddPoint(wxPoint(-45, 0));
    body->AddPoint(wxPoint(-70, 150));
    body->AddPoint(wxPoint(70, 150));
    body->AddPoint(wxPoint(45, 0));
    actor->SetRoot(body);

    auto scarf = make_shared<PolyDrawable>(L"Scarf");
    scarf->SetColor(wxColour(245, 214, 86));
    scarf->SetPosition(wxPoint(0, 8));
    scarf->AddPoint(wxPoint(-40, 0));
    scarf->AddPoint(wxPoint(-42, 18));
    scarf->AddPoint(wxPoint(42, 18));
    scarf->AddPoint(wxPoint(40, 0));
    body->AddChild(scarf);

    auto lleg = make_shared<PolyDrawable>(L"Left Leg");
    lleg->SetColor(wxColour(51, 95, 147));
    lleg->SetPosition(wxPoint(28, 140));
    lleg->AddPoint(wxPoint(-8, 0));
    lleg->AddPoint(wxPoint(-8, 110));
    lleg->AddPoint(wxPoint(8, 110));
    lleg->AddPoint(wxPoint(8, 0));
    body->AddChild(lleg);

    auto rleg = make_shared<PolyDrawable>(L"Right Leg");
    rleg->SetColor(wxColour(51, 95, 147));
    rleg->SetPosition(wxPoint(-28, 140));
    rleg->AddPoint(wxPoint(-8, 0));
    rleg->AddPoint(wxPoint(-8, 110));
    rleg->AddPoint(wxPoint(8, 110));
    rleg->AddPoint(wxPoint(8, 0));
    body->AddChild(rleg);

    auto larm = make_shared<PolyDrawable>(L"Left Arm");
    larm->SetColor(wxColour(227, 96, 82));
    larm->SetPosition(wxPoint(60, 10));
    larm->AddPoint(wxPoint(-6, -6));
    larm->AddPoint(wxPoint(-6, 95));
    larm->AddPoint(wxPoint(8, 95));
    larm->AddPoint(wxPoint(8, -6));
    body->AddChild(larm);

    auto rarm = make_shared<PolyDrawable>(L"Right Arm");
    rarm->SetColor(wxColour(227, 96, 82));
    rarm->SetPosition(wxPoint(-60, 10));
    rarm->AddPoint(wxPoint(-6, -6));
    rarm->AddPoint(wxPoint(-6, 95));
    rarm->AddPoint(wxPoint(8, 95));
    rarm->AddPoint(wxPoint(8, -6));
    body->AddChild(rarm);

    auto lhand = make_shared<PolyDrawable>(L"Left Hand");
    lhand->SetColor(wxColour(253, 218, 180));
    lhand->SetPosition(wxPoint(0, 95));
    lhand->AddPoint(wxPoint(-11, -2));
    lhand->AddPoint(wxPoint(-11, 15));
    lhand->AddPoint(wxPoint(11, 15));
    lhand->AddPoint(wxPoint(11, -2));
    larm->AddChild(lhand);

    auto rhand = make_shared<PolyDrawable>(L"Right Hand");
    rhand->SetColor(wxColour(253, 218, 180));
    rhand->SetPosition(wxPoint(0, 95));
    rhand->AddPoint(wxPoint(-11, -2));
    rhand->AddPoint(wxPoint(-11, 15));
    rhand->AddPoint(wxPoint(11, 15));
    rhand->AddPoint(wxPoint(11, -2));
    rarm->AddChild(rhand);

    auto headb = make_shared<ImageDrawable>(L"Head Bottom", imagesDir + L"/harold_headb.png");
    headb->SetCenter(wxPoint(44, 31));
    headb->SetPosition(wxPoint(0, -5));
    body->AddChild(headb);

    auto headt = make_shared<HeadTop>(L"Head Top", imagesDir + L"/harold_headt_blank.png");
    headt->SetCenter(wxPoint(55, 109));
    headt->SetPosition(wxPoint(0, -31));
    headt->SetLeftEye(wxPoint(38, 62));
    headt->SetRightEye(wxPoint(70, 62));
    headt->SetLeftBrow(wxPoint(25, 40), wxPoint(43, 35));
    headt->SetRightBrow(wxPoint(64, 35), wxPoint(82, 40));
    headt->SetEyeSize(12.0f, 17.0f);
    headb->AddChild(headt);

    actor->AddDrawable(larm);
    actor->AddDrawable(rarm);
    actor->AddDrawable(rhand);
    actor->AddDrawable(lhand);
    actor->AddDrawable(rleg);
    actor->AddDrawable(lleg);
    actor->AddDrawable(body);
    actor->AddDrawable(scarf);
    actor->AddDrawable(headb);
    actor->AddDrawable(headt);

    return actor;
}
