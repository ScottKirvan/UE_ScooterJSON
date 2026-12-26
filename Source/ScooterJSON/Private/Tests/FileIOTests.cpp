#include "FileIO.h"
#include "HAL/FileManager.h"
#include "HAL/PlatformProcess.h"
#include "Misc/AutomationTest.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"

#if WITH_DEV_AUTOMATION_TESTS

namespace
{
	const TCHAR* const TestFolder = TEXT("ScooterJSONTests");

	void DeleteTestFolder()
	{
		IFileManager::Get().DeleteDirectory(*(FPaths::ProjectSavedDir() / TestFolder), false, true);
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FScooterJSONFileRoundTripTest, "ScooterJSON.FileIO.SaveAppendLoad",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FScooterJSONFileRoundTripTest::RunTest(const FString& Parameters)
{
	DeleteTestFolder();
	const FString Name = FString(TestFolder) / TEXT("Sub/file.txt");
	const FString Expected = FPaths::ProjectSavedDir() / Name;
	const FString NonAscii = TEXT("caf\u00e9");
	FString Path, Text;

	TestTrue(TEXT("Save creates parent folders"), UFileIO::SaveTextToFile(EFileLocation::ProjectSaved, Name, TEXT("old"), Path));
	TestEqual(TEXT("Save path"), Path, Expected);
	TestTrue(TEXT("Save overwrites"), UFileIO::SaveTextToFile(EFileLocation::ProjectSaved, Name, NonAscii, Path));

	TArray<uint8> Bytes;
	FFileHelper::LoadFileToArray(Bytes, *Expected);
	TestTrue(TEXT("The file is UTF-8 without a byte-order mark"), Bytes == TArray<uint8>({'c', 'a', 'f', 0xC3, 0xA9}));

	TestTrue(TEXT("Append"), UFileIO::AppendTextToFile(EFileLocation::ProjectSaved, Name, TEXT("1"), Path));
	TestTrue(TEXT("Append without a line break"), UFileIO::AppendTextToFile(EFileLocation::ProjectSaved, Name, TEXT("2"), Path, false));
	TestEqual(TEXT("Append path"), Path, Expected);

	TestTrue(TEXT("Load"), UFileIO::LoadFileToString(EFileLocation::ProjectSaved, Name, Text, Path));
	TestEqual(TEXT("Contents"), Text, NonAscii + TEXT("1\n2"));
	TestEqual(TEXT("Load path"), Path, Expected);
	DeleteTestFolder();
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FScooterJSONFileMissingTest, "ScooterJSON.FileIO.MissingFile",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FScooterJSONFileMissingTest::RunTest(const FString& Parameters)
{
	const FString Name = FString(TestFolder) / TEXT("missing.txt");
	AddExpectedError(TEXT("Failed to load file from"), EAutomationExpectedErrorFlags::Contains, 3);

	using FLocation = TPair<EFileLocation, FString>;
	const FLocation Locations[] = {
		FLocation(EFileLocation::ProjectSaved, FPaths::ProjectSavedDir()),
		FLocation(EFileLocation::ProjectContent, FPaths::ProjectContentDir()),
#if PLATFORM_ANDROID
		FLocation(EFileLocation::UserDocuments, TEXT("/storage/emulated/0/Documents/")),
#else
		FLocation(EFileLocation::UserDocuments, FPlatformProcess::UserDir()),
#endif
	};
	for (const FLocation& Location : Locations)
	{
		FString Text, Path;
		TestFalse(TEXT("Loading a missing file fails"), UFileIO::LoadFileToString(Location.Key, Name, Text, Path));
		TestEqual(TEXT("The attempted path is still returned"), Path, FPaths::Combine(Location.Value, Name));
	}
	return true;
}

#endif
