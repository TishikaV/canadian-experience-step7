/**
 * @file Drawable.h
 * @author Tishika Vashisth
 *
 * Abstract base class for drawable elements of our picture.
 */

#ifndef CANADIANEXPERIENCE_DRAWABLE_H
#define CANADIANEXPERIENCE_DRAWABLE_H

#include <memory>
#include <string>
#include <vector>

#include "AnimChannelAngle.h"

class Actor;
class Timeline;

/**
 * Abstract base class for drawable elements of our picture.
 *
 * A drawable is one part of an actor. Drawable parts can be moved
 * independently.
 */
class Drawable
{
private:
    /// The drawable name
    std::wstring mName;

    /// The position of this drawable relative to its parent
    wxPoint mPosition = wxPoint(0, 0);

    /// The rotation of this drawable relative to its parent
    double mRotation = 0;

    /// The animation channel for animating the angle of this drawable
    AnimChannelAngle mChannel;

protected:
    /**
     * Constructor
     * @param name The drawable name
     */
    Drawable(const std::wstring& name);

    /**
     * Rotate a point by an angle.
     * @param point Point to rotate
     * @param angle Angle in radians
     * @return Rotated point
     */
    static wxPoint RotatePoint(wxPoint point, double angle);

    /// The actual position in the drawing
    wxPoint mPlacedPosition = wxPoint(0, 0);

    /// The actual rotation in the drawing
    double mPlacedRotation = 0;

private:
    std::vector<std::shared_ptr<Drawable>> mChildren;
    Drawable* mParent = nullptr;
    Actor* mActor = nullptr;

public:
    virtual ~Drawable() = default;

    Drawable() = delete;
    Drawable(const Drawable&) = delete;
    void operator=(const Drawable&) = delete;

    void AddChild(const std::shared_ptr<Drawable>& child);
    void Place(wxPoint offset, double rotate);
    void Move(wxPoint delta);
    void SetActor(Actor* actor);
    virtual void SetTimeline(Timeline *timeline);
    virtual void SetKeyframe();
    virtual void GetKeyframe();
    virtual void DeleteKeyframe();

    virtual void Draw(const std::shared_ptr<wxGraphicsContext>& graphics) = 0;
    virtual bool HitTest(wxPoint pos) = 0;

    /**
     * Is this a movable drawable?
     * @return true if movable
     */
    virtual bool IsMovable() { return false; }

    void SetPosition(wxPoint position) { mPosition = position; }
    wxPoint GetPosition() const { return mPosition; }

    void SetRotation(double rotation) { mRotation = rotation; }
    double GetRotation() const { return mRotation; }

    wxPoint GetPlacedPosition() const { return mPlacedPosition; }
    double GetPlacedRotation() const { return mPlacedRotation; }

    Drawable* GetParent() const { return mParent; }
    Actor* GetActor() const { return mActor; }
    const std::wstring& GetName() const { return mName; }
    AnimChannelAngle *GetAngleChannel() { return &mChannel; }
};

#endif //CANADIANEXPERIENCE_DRAWABLE_H
