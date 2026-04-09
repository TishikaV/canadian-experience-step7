/**
 * @file Actor.h
 * @author Tishika Vashisth
 */

#ifndef CANADIANEXPERIENCE_ACTOR_H
#define CANADIANEXPERIENCE_ACTOR_H

#include <memory>
#include <string>
#include <vector>

#include "AnimChannelPoint.h"

class Drawable;
class Picture;

/**
 * Class for actors in our drawings.
 *
 * An actor is some graphical object that consists of
 * one or more parts. Actors can be animated.
 */
class Actor
{
private:
    /// The actor name
    std::wstring mName;

    /// Is this actor enabled (drawable)?
    bool mEnabled = true;

    /// The actor position
    wxPoint mPosition = wxPoint(0, 0);

    /// Is this actor mouse clickable?
    bool mClickable = true;

    /// The root drawable
    std::shared_ptr<Drawable> mRoot;

    /// The drawables in drawing order
    std::vector<std::shared_ptr<Drawable>> mDrawablesInOrder;

    /// The picture this actor is in
    Picture* mPicture = nullptr;

    /// Animation channel for actor position
    AnimChannelPoint mPositionChannel;

public:
    /// Destructor
    virtual ~Actor() {}

    /// Default constructor (disabled)
    Actor() = delete;

    /// Copy constructor (disabled)
    Actor(const Actor&) = delete;

    /// Assignment operator
    void operator=(const Actor&) = delete;

    Actor(const std::wstring& name);

    void Draw(const std::shared_ptr<wxGraphicsContext>& graphics);
    std::shared_ptr<Drawable> HitTest(wxPoint pos);
    bool IsHeadDrawable(const std::shared_ptr<Drawable>& drawable) const;
    void SetRoot(const std::shared_ptr<Drawable>& root);
    void AddDrawable(const std::shared_ptr<Drawable>& drawable);
    void SetPicture(Picture* picture);
    void SetKeyframe();
    void GetKeyframe();
    void DeleteKeyframe();

    /**
     * Get the actor name
     * @return Actor name
     */
    std::wstring GetName() const { return mName; }

    /**
     * Actor is enabled
     * @return enabled status
     */
    bool IsEnabled() const { return mEnabled; }

    /**
     * Set Actor Enabled
     * @param enabled New enabled status
     */
    void SetEnabled(bool enabled) { mEnabled = enabled; }

    /**
     * The actor position
     * @return The actor position as a point
     */
    wxPoint GetPosition() const { return mPosition; }

    /**
     * The actor position
     * @param position The new actor position
     */
    void SetPosition(wxPoint position) { mPosition = position; }

    /**
     * Actor is clickable
     * @return true if actor is clickable
     */
    bool IsClickable() const { return mClickable; }

    /**
     * Actor clickable
     * @param clickable New clickable status
     */
    void SetClickable(bool clickable) { mClickable = clickable; }

    std::shared_ptr<Drawable> GetRoot() const { return mRoot; }

    /**
     * Get the picture this actor is in
     * @return Pointer to picture
     */
    Picture* GetPicture() const { return mPicture; }

    AnimChannelPoint* GetPositionChannel() { return &mPositionChannel; }
};

#endif //CANADIANEXPERIENCE_ACTOR_H
