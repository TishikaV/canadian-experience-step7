/**
 * @file Picture.h
 * @author Tishika Vashisth
 */

#ifndef CANADIANEXPERIENCE_PICTURE_H
#define CANADIANEXPERIENCE_PICTURE_H

#include <algorithm>
#include <memory>
#include <vector>

#include "Timeline.h"

class Actor;
class PictureObserver;

/**
 * The picture we are drawing.
 *
 * There will be one picture object that contains all of
 * our actors, which then contains the drawables.
 */
class Picture
{
private:
    /// The picture size
    wxSize mSize = wxSize(1500, 800);

    /// The observers of this picture
    std::vector<PictureObserver*> mObservers;

    /// The actors in the picture
    std::vector<std::shared_ptr<Actor>> mActors;

    /// The animation timeline
    Timeline mTimeline;

public:
    /**
     * Constructor
     */
    Picture() {}

    /// Copy Constructor (Disabled)
    Picture(const Picture&) = delete;

    /// Assignment Operator (Disabled)
    void operator=(const Picture&) = delete;

    /**
     * Get the picture size
     * @return Picture size in pixels
     */
    wxSize GetSize() { return mSize; }

    /**
     * Set the picture size
     * @param size Picture size in pixels
     */
    void SetSize(wxSize size) { mSize = size; }

    /**
     * Add an observer to this picture.
     * @param observer The observer to add
     */
    void AddObserver(PictureObserver* observer);

    /**
     * Remove an observer from this picture
     * @param observer The observer to remove
     */
    void RemoveObserver(PictureObserver* observer);

    /**
     * Update all observers to indicate the picture has changed.
     */
    void UpdateObservers();

    void AddActor(std::shared_ptr<Actor> actor);
    void Draw(std::shared_ptr<wxGraphicsContext> graphics);
    void SetAnimationTime(double time);

    /**
     * Get a pointer to the Timeline object
     * @return Pointer to the Timeline object
     */
    Timeline *GetTimeline() {return &mTimeline;}

    /**
     * Iterator that iterates over actors in the picture.
     */
    class Iter
    {
    public:
        Iter(std::vector<std::shared_ptr<Actor>>::iterator pos) : mPos(pos) {}

        bool operator!=(const Iter& other) const { return mPos != other.mPos; }
        std::shared_ptr<Actor> operator*() const { return *mPos; }
        const Iter& operator++() { ++mPos; return *this; }

    private:
        std::vector<std::shared_ptr<Actor>>::iterator mPos;
    };

    /**
     * Begin iterator for the picture actors
     * @return iterator at beginning
     */
    Iter begin() { return Iter(mActors.begin()); }

    /**
     * End iterator for the picture actors
     * @return iterator at end
     */
    Iter end() { return Iter(mActors.end()); }
};

#endif //CANADIANEXPERIENCE_PICTURE_H
