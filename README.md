# Velocity-Math

```
// ================================================================
// __      ________ _      ____   _____ _____ _________     __
// \ \    / /  ____| |    / __ \ / ____|_   _|__   __\ \   / /
//  \ \  / /| |__  | |   | |  | | |      | |    | |   \ \_/ /
//   \ \/ / |  __| | |   | |  | | |      | |    | |    \   /
//    \  /  | |____| |___| |__| | |____ _| |_   | |     | |
//     \/   |______|______\____/ \_____|_____|  |_|     |_|
//
//
//  __  __       _______ _    _
// |  \/  |   /\|__   __| |  | |
// | \  / |  /  \  | |  | |__| |
// | |\/| | / /\ \ | |  |  __  |
// | |  | |/ ____ \| |  | |  | |
// |_|  |_/_/    \_\_|  |_|  |_|
//
// The math library used for Velocity Engine
// ================================================================

// Copyright (c) 2026 TinoTheCuteDuck
// SPDX-License-Identifier: MIT
```

Velocity Math is a simple math library made for Velocity Engine. It is not the fastest out there, but it is simple to read and reason about and has all the features I personally need.

# Documentation
## Conventions
The library uses a simple right-handed Y-up coordinate system with -Z being forward.  
Matrices are stored in column major [column][row] order.  
Quaternions and most other types and their methods need normalized vectors/quaternions in order to behave as expected, the library will not do this for you.  
Vectors and matrices have no additional padding, so it is safe to upload them to the GPU directly.

## Types
    - Vector2
    - Vector3
    - Vector4
    - Mat2
    - Mat3
    - Mat4
    - Quaternion

## Installation
Download the zip and link against it in your CMakeLists.txt file or download it as a git submodule and link against it in your CMakeLists.txt file. 