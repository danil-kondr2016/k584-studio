/*
 * Copyright (c) 2025 Danila A. Kondratenko
 *
 * This file is part of K584 Studio.
 *
 * K584 Studio is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * K584 Studio is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with K584 Studio. If not, see <https://www.gnu.org/licenses/>.
 */

#ifndef VERSION_H
#define VERSION_H

#ifdef __cplusplus
#include <QString>
#endif

#define K584_STUDIO_VERSION_MAJOR 1
#define K584_STUDIO_VERSION_MINOR 0
#define K584_STUDIO_VERSION_PATCH 0

#define K584_STUDIO_PRERELEASE_STAGE beta
#define K584_STUDIO_PRERELEASE_INDEX 11

#define ____STR(x) #x
#define ___STR(x) ____STR(x)

#if defined(K584_STUDIO_PRERELEASE_STAGE) && defined(K584_STUDIO_PRERELEASE_INDEX)
#define K584_STUDIO_VERSION_STRING \
___STR(K584_STUDIO_VERSION_MAJOR) "." \
___STR(K584_STUDIO_VERSION_MINOR) "." \
___STR(K584_STUDIO_VERSION_PATCH) "-" \
___STR(K584_STUDIO_PRERELEASE_STAGE) "." \
___STR(K584_STUDIO_PRERELEASE_INDEX)
#elif defined(K584_STUDIO_PRERELEASE_STAGE)
#define K584_STUDIO_VERSION_STRING \
___STR(K584_STUDIO_VERSION_MAJOR) "." \
    ___STR(K584_STUDIO_VERSION_MINOR) "." \
    ___STR(K584_STUDIO_VERSION_PATCH) "-" \
    ___STR(K584_STUDIO_PRERELEASE_STAGE)
#else
#define K584_STUDIO_VERSION_STRING \
___STR(K584_STUDIO_VERSION_MAJOR) "." \
    ___STR(K584_STUDIO_VERSION_MINOR) "." \
    ___STR(K584_STUDIO_VERSION_PATCH)
#endif

#ifdef __cplusplus
const QString K584StudioVersionString(K584_STUDIO_VERSION_STRING);
#endif

#endif // VERSION_H
