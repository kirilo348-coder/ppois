#pragma once

#include <stdexcept>
#include <string>

class GameDomainException : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

class InvalidProjectException : public GameDomainException {
public:
    using GameDomainException::GameDomainException;
};

class InvalidTeamException : public GameDomainException {
public:
    using GameDomainException::GameDomainException;
};

class InvalidSprintException : public GameDomainException {
public:
    using GameDomainException::GameDomainException;
};

class TaskAssignmentException : public GameDomainException {
public:
    using GameDomainException::GameDomainException;
};

class MissingAssetException : public GameDomainException {
public:
    using GameDomainException::GameDomainException;
};

class InvalidBuildException : public GameDomainException {
public:
    using GameDomainException::GameDomainException;
};

class BuildFailureException : public GameDomainException {
public:
    using GameDomainException::GameDomainException;
};

class TestFailureException : public GameDomainException {
public:
    using GameDomainException::GameDomainException;
};

class SaveDataException : public GameDomainException {
public:
    using GameDomainException::GameDomainException;
};

class NetworkSessionException : public GameDomainException {
public:
    using GameDomainException::GameDomainException;
};

class ReleaseException : public GameDomainException {
public:
    using GameDomainException::GameDomainException;
};
