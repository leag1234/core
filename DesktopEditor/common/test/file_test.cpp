/*
 * SPDX-FileCopyrightText: 2026 Euro-Office contributors
 * SPDX-License-Identifier: AGPL-3.0-only
 */

#include "gtest/gtest.h"

#include "../Directory.h"
#include "../File.h"

// --- empty file name ---

// The UTF-8 name is a null pointer then. Linux answers it with EFAULT, so
// without the guard this only aborts under Rosetta or -fsanitize=undefined.
TEST(CFileBinaryEmptyNameTest, open_file_fails)
{
	for (bool bRewrite : { false, true })
	{
		NSFile::CFileBinary oFile;
		EXPECT_FALSE(oFile.OpenFile(L"", bRewrite)) << "bRewrite = " << bRewrite;
	}
}

// The guard must only reject the empty name.
TEST(CFileBinaryEmptyNameTest, open_file_still_opens_a_real_file)
{
	std::wstring sFile = NSFile::CFileBinary::CreateTempFileWithUniqueName(NSDirectory::GetTempPath(), L"eo_open");
	ASSERT_TRUE(NSFile::CFileBinary::SaveToFile(sFile, L"x"));

	NSFile::CFileBinary oFile;
	EXPECT_TRUE(oFile.OpenFile(sFile));
	EXPECT_GT(oFile.GetFileSize(), 0);
	oFile.CloseFile();

	NSFile::CFileBinary::Remove(sFile);
}
