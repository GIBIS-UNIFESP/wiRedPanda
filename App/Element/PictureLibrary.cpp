// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Element/PictureLibrary.h"

#include <QString>

namespace PictureLibraryDetail {

/// The library PictureLibrary::install() was last given.
const PictureLibrary *current = nullptr;

/// Stands in for the library a program failed to install.
class NoLibrary final : public PictureLibrary
{
public:
    std::optional<PictureId> load(const QString &) const override { return std::nullopt; }
};

} // namespace PictureLibraryDetail

void PictureLibrary::install(const PictureLibrary *library)
{
    PictureLibraryDetail::current = library;
}

const PictureLibrary &PictureLibrary::installed()
{
    if (PictureLibraryDetail::current) {
        return *PictureLibraryDetail::current;
    }
    // LCOV_EXCL_START -- a program that installs the presenters never gets here
    Q_ASSERT_X(false, "PictureLibrary::installed()", "no PictureLibrary is installed: call installPresenters() first");
    static const PictureLibraryDetail::NoLibrary none;
    return none;
    // LCOV_EXCL_STOP
}
