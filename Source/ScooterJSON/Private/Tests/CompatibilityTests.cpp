#include "FileIO.h"
#include "JSONBlueprintLibrary.h"
#include "Misc/AutomationTest.h"
#include "UObject/SoftObjectPath.h"
#include "UObject/UnrealType.h"

#if WITH_DEV_AUTOMATION_TESTS

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FScooterJSONRedirectsTest, "ScooterJSON.Compatibility.OldScriptPathsResolve",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FScooterJSONRedirectsTest::RunTest(const FString& Parameters)
{
	using FMovedType = TPair<const TCHAR*, const UObject*>;
	const FMovedType Moved[] = {
		FMovedType(TEXT("JSONBlueprintLibrary"), UJSONBlueprintLibrary::StaticClass()),
		FMovedType(TEXT("FileIO"), UFileIO::StaticClass()),
		FMovedType(TEXT("EJSONFieldType"), StaticEnum<EJSONFieldType>()),
		FMovedType(TEXT("EJSONArrayType"), StaticEnum<EJSONArrayType>()),
		FMovedType(TEXT("EFileLocation"), StaticEnum<EFileLocation>()),
	};
	for (const FMovedType& Type : Moved)
	{
		const FString OldPath = FString(TEXT("/Script/ScooterUtilsBPLibraryModule.")) + Type.Key;
		TestEqual(OldPath + TEXT(" new location"), Type.Value->GetPathName(), FString(TEXT("/Script/ScooterJSON.")) + Type.Key);

		FSoftObjectPath Path(OldPath);
		Path.FixupCoreRedirects();
		TestTrue(OldPath + TEXT(" resolves to the moved type"), Path.TryLoad() == Type.Value);
	}
	return true;
}

// Saved Blueprints refer to functions, parameters and enum values by name, and only the type paths have redirects.
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FScooterJSONNamesTest, "ScooterJSON.Compatibility.NamesAreUnchanged",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FScooterJSONNamesTest::RunTest(const FString& Parameters)
{
	const auto Describe = [](const UClass* Class)
	{
		TArray<FString> Functions;
		for (TFieldIterator<UFunction> Function(Class, EFieldIteratorFlags::ExcludeSuper); Function; ++Function)
		{
			TArray<FString> Params;
			for (TFieldIterator<FProperty> Param(*Function); Param; ++Param)
			{
				Params.Add(Param->GetName());
			}
			Functions.Add(Function->GetName() + TEXT("(") + FString::Join(Params, TEXT(",")) + TEXT(")"));
		}
		Functions.Sort();
		return FString::Join(Functions, TEXT("\n"));
	};
	const auto DescribeEnum = [](const UEnum* Enum)
	{
		TArray<FString> Values;
		for (int32 Index = 0; Index < Enum->NumEnums() - 1; ++Index)
		{
			Values.Add(FString::Printf(TEXT("%s=%lld"), *Enum->GetNameStringByIndex(Index), Enum->GetValueByIndex(Index)));
		}
		return FString::Join(Values, TEXT(","));
	};

	TestEqual(TEXT("JSON functions"), Describe(UJSONBlueprintLibrary::StaticClass()),
		TEXT("AddArrayField(ArrayType,JSONString,FieldName,Values,ReturnValue)\n")
		TEXT("AddField(FieldType,JSONString,FieldName,Value,ReturnValue)\n")
		TEXT("AddNullField(JSONString,FieldName,ReturnValue)\n")
		TEXT("AddObjectField(JSONString,FieldName,NestedJSON,ReturnValue)\n")
		TEXT("GetAllFieldNames(JSONString,OutFieldNames,ReturnValue)\n")
		TEXT("GetArrayField(ArrayType,JSONString,FieldName,OutValues,ReturnValue)\n")
		TEXT("GetBooleanField(JSONString,FieldName,OutValue,ReturnValue)\n")
		TEXT("GetNumberField(JSONString,FieldName,OutValue,ReturnValue)\n")
		TEXT("GetObjectField(JSONString,FieldName,OutJSON,ReturnValue)\n")
		TEXT("GetStringField(JSONString,FieldName,OutValue,ReturnValue)\n")
		TEXT("HasField(JSONString,FieldName,ReturnValue)\n")
		TEXT("IsFieldNull(JSONString,FieldName,ReturnValue)\n")
		TEXT("IsValidJSON(JSONString,ReturnValue)\n")
		TEXT("MergeJSON(JSONString1,JSONString2,ReturnValue)\n")
		TEXT("MinifyJSON(JSONString,ReturnValue)\n")
		TEXT("PrettyPrintJSON(JSONString,ReturnValue)\n")
		TEXT("RemoveField(JSONString,FieldName,bSuccess,ReturnValue)"));
	TestEqual(TEXT("File IO functions"), Describe(UFileIO::StaticClass()),
		TEXT("AppendTextToFile(SaveLocation,FileName,Content,OutFullPath,bAddLineBreak,ReturnValue)\n")
		TEXT("LoadFileToString(LoadLocation,FileName,OutString,OutFilePath,ReturnValue)\n")
		TEXT("SaveTextToFile(SaveLocation,FileName,Content,OutFullPath,ReturnValue)"));
	TestEqual(TEXT("EJSONFieldType"), DescribeEnum(StaticEnum<EJSONFieldType>()), TEXT("String=0,Number=1,Boolean=2"));
	TestEqual(TEXT("EJSONArrayType"), DescribeEnum(StaticEnum<EJSONArrayType>()), TEXT("String=0,Number=1,Object=2"));
	TestEqual(TEXT("EFileLocation"), DescribeEnum(StaticEnum<EFileLocation>()), TEXT("ProjectSaved=0,UserDocuments=1,ProjectContent=2"));
	return true;
}

#endif
