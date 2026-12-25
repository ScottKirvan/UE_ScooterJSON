#include "JSONBlueprintLibrary.h"
#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FScooterJSONAddFieldTest, "ScooterJSON.JSON.Creation.AddField",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FScooterJSONAddFieldTest::RunTest(const FString& Parameters)
{
	const auto Add = [](EJSONFieldType Type, const TCHAR* JSON, const TCHAR* Value)
	{
		return UJSONBlueprintLibrary::AddField(Type, JSON, TEXT("f"), Value);
	};

	TestEqual(TEXT("String"), Add(EJSONFieldType::String, TEXT(""), TEXT("Bob")), TEXT("{\"f\":\"Bob\"}"));
	TestEqual(TEXT("Special characters are escaped"), Add(EJSONFieldType::String, TEXT(""), TEXT("a\"b\\c\n")), TEXT("{\"f\":\"a\\\"b\\\\c\\n\"}"));
	TestEqual(TEXT("Whole number"), Add(EJSONFieldType::Number, TEXT(""), TEXT("100")), TEXT("{\"f\":100}"));
	TestEqual(TEXT("Fraction"), Add(EJSONFieldType::Number, TEXT(""), TEXT("-2.5")), TEXT("{\"f\":-2.5}"));
	TestEqual(TEXT("Non-numeric text becomes 0"), Add(EJSONFieldType::Number, TEXT(""), TEXT("hello")), TEXT("{\"f\":0}"));
	TestEqual(TEXT("Numbers are limited to float precision"), Add(EJSONFieldType::Number, TEXT(""), TEXT("16777217")), TEXT("{\"f\":16777216}"));

	for (const TCHAR* Truthy : {TEXT("true"), TEXT("YES"), TEXT("on"), TEXT("1")})
	{
		TestEqual(FString::Printf(TEXT("Boolean from '%s'"), Truthy), Add(EJSONFieldType::Boolean, TEXT(""), Truthy), TEXT("{\"f\":true}"));
	}
	for (const TCHAR* Falsy : {TEXT("false"), TEXT("0"), TEXT(""), TEXT("banana")})
	{
		TestEqual(FString::Printf(TEXT("Boolean from '%s'"), Falsy), Add(EJSONFieldType::Boolean, TEXT(""), Falsy), TEXT("{\"f\":false}"));
	}

	TestEqual(TEXT("Existing fields are kept"), Add(EJSONFieldType::Number, TEXT("{ \"a\" : 1 }"), TEXT("2")), TEXT("{\"a\":1,\"f\":2}"));
	TestEqual(TEXT("An existing field is replaced"), Add(EJSONFieldType::String, TEXT("{\"f\":1}"), TEXT("x")), TEXT("{\"f\":\"x\"}"));
	TestEqual(TEXT("Invalid input starts over with an empty object"), Add(EJSONFieldType::Number, TEXT("not json"), TEXT("1")), TEXT("{\"f\":1}"));
	TestEqual(TEXT("A top-level array starts over with an empty object"), Add(EJSONFieldType::Number, TEXT("[1,2]"), TEXT("1")), TEXT("{\"f\":1}"));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FScooterJSONAddArrayFieldTest, "ScooterJSON.JSON.Creation.AddArrayField",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FScooterJSONAddArrayFieldTest::RunTest(const FString& Parameters)
{
	const auto Add = [](EJSONArrayType Type, const TArray<FString>& Values)
	{
		return UJSONBlueprintLibrary::AddArrayField(Type, TEXT(""), TEXT("f"), Values);
	};

	TestEqual(TEXT("Strings"), Add(EJSONArrayType::String, {TEXT("sword"), TEXT("1")}), TEXT("{\"f\":[\"sword\",\"1\"]}"));
	TestEqual(TEXT("Numbers"), Add(EJSONArrayType::Number, {TEXT("100"), TEXT("2.5"), TEXT("x")}), TEXT("{\"f\":[100,2.5,0]}"));
	TestEqual(TEXT("Objects, skipping invalid ones"), Add(EJSONArrayType::Object, {TEXT("{ \"a\": 1 }"), TEXT("nope"), TEXT("{}")}), TEXT("{\"f\":[{\"a\":1},{}]}"));
	TestEqual(TEXT("Empty"), Add(EJSONArrayType::String, {}), TEXT("{\"f\":[]}"));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FScooterJSONAddObjectAndNullFieldTest, "ScooterJSON.JSON.Creation.AddObjectAndNullField",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FScooterJSONAddObjectAndNullFieldTest::RunTest(const FString& Parameters)
{
	TestEqual(TEXT("Object"), UJSONBlueprintLibrary::AddObjectField(TEXT("{\"a\":1}"), TEXT("f"), TEXT("{\"x\":[1,2]}")), TEXT("{\"a\":1,\"f\":{\"x\":[1,2]}}"));
	TestEqual(TEXT("An invalid nested object becomes empty"), UJSONBlueprintLibrary::AddObjectField(TEXT(""), TEXT("f"), TEXT("nope")), TEXT("{\"f\":{}}"));
	TestEqual(TEXT("Null"), UJSONBlueprintLibrary::AddNullField(TEXT("{\"a\":1}"), TEXT("f")), TEXT("{\"a\":1,\"f\":null}"));
	TestEqual(TEXT("Null on invalid input"), UJSONBlueprintLibrary::AddNullField(TEXT("nope"), TEXT("f")), TEXT("{\"f\":null}"));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FScooterJSONRemoveFieldTest, "ScooterJSON.JSON.Creation.RemoveField",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FScooterJSONRemoveFieldTest::RunTest(const FString& Parameters)
{
	bool bSuccess = false;
	TestEqual(TEXT("Existing field"), UJSONBlueprintLibrary::RemoveField(TEXT("{\"a\":1,\"b\":2}"), TEXT("b"), bSuccess), TEXT("{\"a\":1}"));
	TestTrue(TEXT("Existing field reports success"), bSuccess);

	TestEqual(TEXT("Missing field"), UJSONBlueprintLibrary::RemoveField(TEXT("{ \"a\": 1 }"), TEXT("z"), bSuccess), TEXT("{\"a\":1}"));
	TestFalse(TEXT("Missing field reports failure"), bSuccess);

	bSuccess = true;
	TestEqual(TEXT("Invalid input is returned unchanged"), UJSONBlueprintLibrary::RemoveField(TEXT("nope"), TEXT("a"), bSuccess), TEXT("nope"));
	TestFalse(TEXT("Invalid input reports failure"), bSuccess);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FScooterJSONMergeTest, "ScooterJSON.JSON.Creation.MergeJSON",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FScooterJSONMergeTest::RunTest(const FString& Parameters)
{
	TestEqual(TEXT("The second object wins"), UJSONBlueprintLibrary::MergeJSON(TEXT("{\"a\":1,\"b\":2}"), TEXT("{\"b\":3,\"c\":4}")), TEXT("{\"a\":1,\"b\":3,\"c\":4}"));
	TestEqual(TEXT("Nested objects are replaced, not merged"), UJSONBlueprintLibrary::MergeJSON(TEXT("{\"o\":{\"x\":1}}"), TEXT("{\"o\":{\"y\":2}}")), TEXT("{\"o\":{\"y\":2}}"));
	TestEqual(TEXT("Invalid first"), UJSONBlueprintLibrary::MergeJSON(TEXT("nope"), TEXT("{\"a\":1}")), TEXT("{\"a\":1}"));
	TestEqual(TEXT("Invalid second"), UJSONBlueprintLibrary::MergeJSON(TEXT("{ \"a\": 1 }"), TEXT("nope")), TEXT("{\"a\":1}"));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FScooterJSONFormatTest, "ScooterJSON.JSON.Creation.PrettyPrintAndMinify",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FScooterJSONFormatTest::RunTest(const FString& Parameters)
{
	const FString Compact = TEXT("{\"name\":\"Bob\",\"list\":[1,2],\"o\":{\"x\":null}}");
	const FString Pretty = UJSONBlueprintLibrary::PrettyPrintJSON(Compact);

	TestEqual(TEXT("Pretty print uses tabs"), UJSONBlueprintLibrary::PrettyPrintJSON(TEXT("{\"a\":1,\"b\":true}")).Replace(TEXT("\r\n"), TEXT("\n")), TEXT("{\n\t\"a\": 1,\n\t\"b\": true\n}"));
	TestEqual(TEXT("Minify reverses pretty print"), UJSONBlueprintLibrary::MinifyJSON(Pretty), Compact);
	TestEqual(TEXT("Invalid input to pretty print is unchanged"), UJSONBlueprintLibrary::PrettyPrintJSON(TEXT("no pe")), TEXT("no pe"));
	TestEqual(TEXT("Invalid input to minify is unchanged"), UJSONBlueprintLibrary::MinifyJSON(TEXT("[ 1, 2 ]")), TEXT("[ 1, 2 ]"));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FScooterJSONQueryTest, "ScooterJSON.JSON.Parsing.Queries",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FScooterJSONQueryTest::RunTest(const FString& Parameters)
{
	TestTrue(TEXT("An object is valid"), UJSONBlueprintLibrary::IsValidJSON(TEXT("{\"a\":1}")));
	TestTrue(TEXT("An empty object is valid"), UJSONBlueprintLibrary::IsValidJSON(TEXT("{}")));
	for (const TCHAR* Invalid : {TEXT(""), TEXT("nope"), TEXT("{\"broken\":"), TEXT("[1,2]"), TEXT("5")})
	{
		TestFalse(FString::Printf(TEXT("'%s' is not valid"), Invalid), UJSONBlueprintLibrary::IsValidJSON(Invalid));
	}

	const FString JSON = TEXT("{\"a\":1,\"n\":null}");
	TestTrue(TEXT("HasField finds a field"), UJSONBlueprintLibrary::HasField(JSON, TEXT("a")));
	TestTrue(TEXT("HasField finds a null field"), UJSONBlueprintLibrary::HasField(JSON, TEXT("n")));
	TestFalse(TEXT("HasField on a missing field"), UJSONBlueprintLibrary::HasField(JSON, TEXT("z")));
	TestFalse(TEXT("HasField on invalid input"), UJSONBlueprintLibrary::HasField(TEXT("nope"), TEXT("a")));
	TestTrue(TEXT("IsFieldNull on null"), UJSONBlueprintLibrary::IsFieldNull(JSON, TEXT("n")));
	TestFalse(TEXT("IsFieldNull on a value"), UJSONBlueprintLibrary::IsFieldNull(JSON, TEXT("a")));
	TestFalse(TEXT("IsFieldNull on a missing field"), UJSONBlueprintLibrary::IsFieldNull(JSON, TEXT("z")));

	TArray<FString> Names = {TEXT("stale")};
	TestTrue(TEXT("GetAllFieldNames on an object"), UJSONBlueprintLibrary::GetAllFieldNames(JSON, Names));
	TestEqual(TEXT("Field names"), FString::Join(Names, TEXT(",")), TEXT("a,n"));
	TestFalse(TEXT("GetAllFieldNames on invalid input"), UJSONBlueprintLibrary::GetAllFieldNames(TEXT("nope"), Names));
	TestEqual(TEXT("Invalid input leaves the names alone"), Names.Num(), 2);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FScooterJSONGetValueTest, "ScooterJSON.JSON.Parsing.Values",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FScooterJSONGetValueTest::RunTest(const FString& Parameters)
{
	const FString JSON = TEXT("{\"s\":\"Bob\",\"n\":25.5,\"b\":true,\"numeric\":\"12\"}");

	FString Text;
	TestTrue(TEXT("String field"), UJSONBlueprintLibrary::GetStringField(JSON, TEXT("s"), Text));
	TestEqual(TEXT("String value"), Text, TEXT("Bob"));
	TestTrue(TEXT("Number read as a string"), UJSONBlueprintLibrary::GetStringField(JSON, TEXT("n"), Text));
	TestEqual(TEXT("Number text"), Text, TEXT("25.5"));

	float Number = 0.0f;
	TestTrue(TEXT("Number field"), UJSONBlueprintLibrary::GetNumberField(JSON, TEXT("n"), Number));
	TestEqual(TEXT("Number value"), Number, 25.5f);
	TestTrue(TEXT("Numeric string read as a number"), UJSONBlueprintLibrary::GetNumberField(JSON, TEXT("numeric"), Number));
	TestEqual(TEXT("Numeric string value"), Number, 12.0f);

	bool bValue = false;
	TestTrue(TEXT("Boolean field"), UJSONBlueprintLibrary::GetBooleanField(JSON, TEXT("b"), bValue));
	TestTrue(TEXT("Boolean value"), bValue);

	Text = TEXT("untouched");
	TestFalse(TEXT("Missing field"), UJSONBlueprintLibrary::GetStringField(JSON, TEXT("z"), Text));
	TestFalse(TEXT("Invalid input"), UJSONBlueprintLibrary::GetStringField(TEXT("nope"), TEXT("s"), Text));
	TestEqual(TEXT("Failure leaves the output alone"), Text, TEXT("untouched"));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FScooterJSONGetContainerTest, "ScooterJSON.JSON.Parsing.ArraysAndObjects",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FScooterJSONGetContainerTest::RunTest(const FString& Parameters)
{
	const FString JSON = TEXT("{\"s\":[\"a\",\"b\"],\"n\":[100,25.5],\"o\":[{\"x\":1},7,{\"y\":2}],\"obj\":{\"k\":[1]},\"v\":1}");

	const auto Get = [this, &JSON](EJSONArrayType Type, const TCHAR* Field)
	{
		TArray<FString> Values = {TEXT("stale")};
		TestTrue(FString::Printf(TEXT("Array '%s'"), Field), UJSONBlueprintLibrary::GetArrayField(Type, JSON, Field, Values));
		return FString::Join(Values, TEXT("|"));
	};
	TestEqual(TEXT("String array"), Get(EJSONArrayType::String, TEXT("s")), TEXT("a|b"));
	TestEqual(TEXT("Number array always has a decimal point"), Get(EJSONArrayType::Number, TEXT("n")), TEXT("100.0|25.5"));
	TestEqual(TEXT("Object array skips other elements"), Get(EJSONArrayType::Object, TEXT("o")), TEXT("{\"x\":1}|{\"y\":2}"));

	TArray<FString> Values = {TEXT("untouched")};
	TestFalse(TEXT("A field that isn't an array"), UJSONBlueprintLibrary::GetArrayField(EJSONArrayType::String, JSON, TEXT("v"), Values));
	TestFalse(TEXT("A missing array"), UJSONBlueprintLibrary::GetArrayField(EJSONArrayType::String, JSON, TEXT("z"), Values));
	TestEqual(TEXT("Failure leaves the values alone"), FString::Join(Values, TEXT("|")), TEXT("untouched"));

	FString Nested;
	TestTrue(TEXT("Object field"), UJSONBlueprintLibrary::GetObjectField(JSON, TEXT("obj"), Nested));
	TestEqual(TEXT("Object value"), Nested, TEXT("{\"k\":[1]}"));
	TestFalse(TEXT("A field that isn't an object"), UJSONBlueprintLibrary::GetObjectField(JSON, TEXT("v"), Nested));
	return true;
}

#endif
