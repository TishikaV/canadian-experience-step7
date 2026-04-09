/**
 * @file Actor.cpp
 * @author Tishika Vashisth
 */

#include "pch.h"

#include "Actor.h"

#include "Drawable.h"
#include "Picture.h"

using namespace std;

Actor::Actor(const std::wstring& name) : mName(name)
{
    mPositionChannel.SetName(name + L":position");
}

/**
 * Draw this actor
 * @param graphics The Graphics object we are drawing on
 */
void Actor::Draw(const shared_ptr<wxGraphicsContext>& graphics)
{
    // Don't draw if not enabled
    if (!mEnabled)
        return;

    // This takes care of determining the absolute placement
    // of all of the child drawables. We have to determine this
    // in tree order, which may not be the order we draw.
    if (mRoot != nullptr)
        mRoot->Place(mPosition, 0);

    for (auto drawable : mDrawablesInOrder)
    {
        drawable->Draw(graphics);
    }
}

/**
 * Test to see if a mouse click is on this actor.
 * @param pos Mouse position on drawing
 * @return A drawable object we clicked on or nullptr if we missed.
 */
shared_ptr<Drawable> Actor::HitTest(wxPoint pos)
{
    // If not enabled or not clickable, we indicate no hit.
    if (!mClickable || !mEnabled)
        return nullptr;

    // Since this list is in drawing order, we really want to know the last thing drawn
    // under the mouse, since it will be on top. So, we reverse iterate over the list.
    for (auto d = mDrawablesInOrder.rbegin(); d != mDrawablesInOrder.rend(); d++)
    {
        auto drawable = *d;
        if (drawable->HitTest(pos))
            return drawable;
    }

    return nullptr;
}

bool Actor::IsHeadDrawable(const shared_ptr<Drawable>& drawable) const
{
    if (drawable == nullptr)
    {
        return false;
    }

    auto name = drawable->GetName();
    return name.find(L"head") != wstring::npos;
}

/**
 * Set the root drawable for the actor
 * @param root Pointer to root drawable
 */
void Actor::SetRoot(const shared_ptr<Drawable>& root)
{
    mRoot = root;
    if (mRoot != nullptr)
    {
        mRoot->SetActor(this);
    }
}

/**
 * Add a drawable to this actor
 * @param drawable The drawable to add
 */
void Actor::AddDrawable(const shared_ptr<Drawable>& drawable)
{
    mDrawablesInOrder.push_back(drawable);
    if (drawable != nullptr)
    {
        drawable->SetActor(this);
    }
}

/**
 * Set the picture this actor is in
 * @param picture The picture pointer
 */
void Actor::SetPicture(Picture* picture)
{
    mPicture = picture;

    if (mPicture != nullptr)
    {
        mPicture->GetTimeline()->AddChannel(&mPositionChannel);
        for (auto drawable : mDrawablesInOrder)
        {
            drawable->SetTimeline(mPicture->GetTimeline());
        }
    }
}

/**
 * Set keyframes for the actor and all drawables.
 */
void Actor::SetKeyframe()
{
    mPositionChannel.SetKeyframe(mPosition);

    for (auto drawable : mDrawablesInOrder)
    {
        drawable->SetKeyframe();
    }
}

/**
 * Get keyframes for the actor and all drawables.
 */
void Actor::GetKeyframe()
{
    if (mPositionChannel.IsValid())
    {
        mPosition = mPositionChannel.GetPoint();
    }

    for (auto drawable : mDrawablesInOrder)
    {
        drawable->GetKeyframe();
    }
}

/**
 * Delete keyframes for the actor and all drawables.
 */
void Actor::DeleteKeyframe()
{
    mPositionChannel.DeleteKeyframe();

    for (auto drawable : mDrawablesInOrder)
    {
        drawable->DeleteKeyframe();
    }
}
