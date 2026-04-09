/**
 * @file FriendFactory.h
 * @author Tishika Vashisth
 *
 * Factory class that builds a second character.
 */

#ifndef CANADIANEXPERIENCE_FRIENDFACTORY_H
#define CANADIANEXPERIENCE_FRIENDFACTORY_H

#include <memory>
#include <string>

class Actor;

/**
 * Factory class that builds a second character.
 */
class FriendFactory
{
public:
    std::shared_ptr<Actor> Create(std::wstring imagesDir);
};

#endif //CANADIANEXPERIENCE_FRIENDFACTORY_H
