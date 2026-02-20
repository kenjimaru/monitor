# Study Discipline App

A C++ scoring engine designed to reduce procrastination and reinforce study-focused behavior through structured daily and weekly event tracking.

---

# Purpose

This project implements a behavior-based scoring system to:

- Reward academic consistency
- Penalize passive procrastination
- Track physical activity (gym sessions)
- Encourage structured routines
- Provide measurable productivity metrics

The system is designed with anti-procrastination mechanics and weekly reinforcement logic.

---

# Architecture Overview

Core modules:

- `Scoring.hpp / Scoring.cpp`  
  Daily scoring logic

- `Time.hpp / Time.cpp`  
  Timestamp and date utilities

- `Event.hpp`  
  Event type definitions

---

# Event Model

Each event contains:

- `eventType`
- timestamp
- optional metadata (course, duration, etc.)

# Example event types

- Lecture
- Tutorial
- Self-study
- Gym
- Water intake
- Sleep tracking
- Deep work session

---

# Scoring Logic

Daily scoring includes:

- Attendance uniqueness check (no double counting)
- Water intake cap
- Gym sessions
- Study session weighting
- Configurable `ScoreConfig`

Weekly scoring:

- Minimum 1 gym session required
- Recommended target (configurable)
- Bonus scaling
- Weekly penalty if zero activity

---

## Build Instructions

# Using CMake

```bash
mkdir build
cd build
cmake ..
make