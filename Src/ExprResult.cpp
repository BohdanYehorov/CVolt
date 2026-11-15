//
// Created by bohdan on 28.01.26.
//

#include "Volt/Core/TypeChecker/ExprResult.h"
#include "Volt/Core/TypeChecker/ExprAddress.h"

namespace Volt
{
	ExprResult *ExprResult::CreateRaw(CompilationContext &CContext)
	{
		return CContext.MainArena.Create<ExprResult>();
	}

	ExprResult *ExprResult::CreateInteger(QualType IntType, const llvm::APSInt& Integer, Arena& MainArena)
	{
		VoltAssert(IntType->IsIntegerType());

		auto Value = MainArena.Create<ExprResult>();
		Value->Type = IntType;
		Value->Storage.Construct<llvm::APSInt>(Integer);
		Value->bIsEmpty = false;
		return Value;
	}

	ExprResult *ExprResult::CreateFloat(QualType FloatType, const llvm::APFloat& Float, Arena& MainArena)
	{
		auto Value = MainArena.Create<ExprResult>();
		Value->Type = FloatType;
		Value->Storage.Construct<llvm::APFloat>(Float);
		Value->bIsEmpty = false;
		return Value;
	}

	ExprResult *ExprResult::CreateBool(QualType BoolType, bool Bool, Arena& MainArena)
	{
		auto Value = MainArena.Create<ExprResult>();
		Value->Type = BoolType;
		Value->Storage.Construct<bool>(Bool);
		Value->bIsEmpty = false;
		return Value;
	}

	ExprResult *ExprResult::CreateChar(QualType CharType, char Char, Arena &MainArena)
	{
		auto Value = MainArena.Create<ExprResult>();
		Value->Type = CharType;
		Value->Storage.Construct<char>(Char);
		Value->bIsEmpty = false;
		return Value;
	}

	ExprResult *ExprResult::CreatePointer(QualType PointerType, ExprAddress *Pointer, Arena &MainArena)
	{
		auto Value = MainArena.Create<ExprResult>();
		Value->Type = PointerType;
		Value->Storage.Construct<ExprAddress*>(Pointer);
		Value->bIsEmpty = false;
		return Value;
	}

	ExprResult *ExprResult::CreateEmpty(QualType Type, Arena& MainArena)
	{
		auto Value = MainArena.Create<ExprResult>();
		Value->Type = Type;
		Value->bIsEmpty = true;
		return Value;
	}

	ExprResult::~ExprResult()
	{
		if (bIsEmpty) return;

		switch (Type->GetCategory())
		{
			case TypeCategory::Integer:
				Storage.As<llvm::APSInt>().~APSInt();
				break;
			case TypeCategory::FloatingPoint:
				Storage.As<llvm::APFloat>().~APFloat();
				break;
			default:
				break;
		}
	}

	ExprResult *ExprResult::CastTo(QualType To, bool Explicit, CompilationContext &CContext)
	{
		if (Type == To)
			return this;

		if (!Type.CastTo(To, Explicit))
			return nullptr;

		if (bIsEmpty)
			return CreateEmpty(To, CContext.MainArena);

		switch (Type->GetCategory())
		{
			case TypeCategory::Boolean:
				return CastBooleanTo(To, Explicit, CContext);

			case TypeCategory::Char:
				return CastCharTo(To, Explicit, CContext);

			case TypeCategory::Integer:
				return CastIntegerTo(To, Explicit, CContext);

			case TypeCategory::FloatingPoint:
				return CastFloatTo(To, Explicit, CContext);

			default:
				return nullptr;
		}
	}

	ExprResult *ExprResult::CreateCmp(ExprResult *Right, OperatorType Op, CompilationContext &CContext) const
	{
		using enum OperatorType;

		VoltAssert(!bIsEmpty && !Right->bIsEmpty && "Cannot create binary for empty value");
		VoltAssert(Type == Right->Type && "Cannot create binary for different types");

		if (Type->IsIntegerType())
		{
			const llvm::APSInt& LeftVal  = GetInt();
			const llvm::APSInt& RightVal = Right->GetInt();
			bool Result;

			switch (Op)
			{
				case Equal:       Result = LeftVal == RightVal; break;
				case NotEqual:    Result = LeftVal != RightVal; break;
				case Less:        Result = LeftVal < RightVal;  break;
				case LessEqual:   Result = LeftVal <= RightVal; break;
				case Grater:      Result = LeftVal > RightVal;  break;
				case GraterEqual: Result = LeftVal >= RightVal; break;
				default: VoltUnreachable("Unknown comparison operator");
			}

			return CreateBool(CContext.GetBoolType(), Result, CContext.MainArena);
		}

		if (Type->IsFloatingPointType())
		{
			const llvm::APFloat& LeftVal  = GetFloat();
			const llvm::APFloat& RightVal = Right->GetFloat();
			bool Result;

			switch (Op)
			{
				case Equal:       Result = LeftVal == RightVal; break;
				case NotEqual:    Result = LeftVal != RightVal; break;
				case Less:        Result = LeftVal < RightVal;  break;
				case LessEqual:   Result = LeftVal <= RightVal; break;
				case Grater:      Result = LeftVal > RightVal;  break;
				case GraterEqual: Result = LeftVal >= RightVal; break;
				default: VoltUnreachable("Unknown comparison operator");
			}

			return CreateBool(CContext.GetBoolType(), Result, CContext.MainArena);
		}

		if (Type->IsCharType() || Type->IsBoolType())
		{
			auto LeftVal  = static_cast<Int32>(Type->IsCharType() ? GetChar() : GetBool());
			auto RightVal = static_cast<Int32>(Type->IsCharType() ? Right->GetChar() : Right->GetBool());
			bool Result;

			switch (Op)
			{
				case Equal:    Result = LeftVal == RightVal; break;
				case NotEqual: Result = LeftVal != RightVal; break;
				default:  VoltUnreachable("Invalid comparison operator for this type");
			}

			return CreateBool(CContext.GetBoolType(), Result, CContext.MainArena);
		}

		VoltUnreachable("Cannot compare this type");
	}

	ExprResult *ExprResult::CreateAdd(ExprResult *Right, CompilationContext &CContext) const
	{
		VoltAssert(!bIsEmpty && !Right->bIsEmpty && "Cannot create binary for empty value");
		VoltAssert(Type == Right->Type && "Cannot create binary for different types");

		if (auto IntType = Type.CastAs<IntegerType>())
			return CreateInteger(IntType, GetInt() + Right->GetInt(), CContext.MainArena);

		if (auto FloatType = Type.CastAs<FloatingPointType>())
			return CreateFloat(FloatType, GetFloat() + Right->GetFloat(), CContext.MainArena);

		VoltUnreachable("Cannot apply operator add to non-float and non-integer type");
	}

	ExprResult *ExprResult::CreateSub(ExprResult *Right, CompilationContext &CContext) const
	{
		VoltAssert(!bIsEmpty && !Right->bIsEmpty && "Cannot create binary for empty value");
		VoltAssert(Type == Right->Type && "Cannot create binary for different types");

		if (auto IntType = Type.CastAs<IntegerType>())
			return CreateInteger(IntType, GetInt() - Right->GetInt(), CContext.MainArena);

		if (auto FloatType = Type.CastAs<FloatingPointType>())
			return CreateFloat(FloatType, GetFloat() - Right->GetFloat(), CContext.MainArena);

		VoltUnreachable("Cannot apply operator sub to non-float and non-integer type");
	}

	ExprResult *ExprResult::CreateMul(ExprResult *Right, CompilationContext &CContext) const
	{
		VoltAssert(!bIsEmpty && !Right->bIsEmpty && "Cannot create binary for empty value");
		VoltAssert(Type == Right->Type && "Cannot create binary for different types");

		if (auto IntType = Type.CastAs<IntegerType>())
			return CreateInteger(IntType, GetInt() * Right->GetInt(), CContext.MainArena);

		if (auto FloatType = Type.CastAs<FloatingPointType>())
			return CreateFloat(FloatType, GetFloat() * Right->GetFloat(), CContext.MainArena);

		VoltUnreachable("Cannot apply operator mul to non-float and non-integer type");
	}

	ExprResult *ExprResult::CreateDiv(ExprResult *Right, CompilationContext &CContext) const
	{
		VoltAssert(!bIsEmpty && !Right->bIsEmpty && "Cannot create binary for empty value");
		VoltAssert(Type == Right->Type && "Cannot create binary for different types");

		if (auto IntType = Type.CastAs<IntegerType>())
			return CreateInteger(IntType, GetInt() / Right->GetInt(), CContext.MainArena);

		if (auto FloatType = Type.CastAs<FloatingPointType>())
			return CreateFloat(FloatType, GetFloat() / Right->GetFloat(), CContext.MainArena);

		VoltUnreachable("Cannot apply operator div to non-float and non-integer type");
	}

	ExprResult *ExprResult::CreateMod(ExprResult *Right, CompilationContext &CContext) const
	{
		VoltAssert(!bIsEmpty && !Right->bIsEmpty && "Cannot create binary for empty value");
		VoltAssert(Type == Right->Type && "Cannot create binary for different types");

		if (auto IntType = Type.CastAs<IntegerType>())
			return CreateInteger(IntType, GetInt() % Right->GetInt(), CContext.MainArena);

		VoltUnreachable("Cannot apply operator mod to non-integer type");
	}

	ExprResult *ExprResult::CreateBitAnd(ExprResult *Right, CompilationContext &CContext) const
	{
		VoltAssert(!bIsEmpty && !Right->bIsEmpty && "Cannot create binary for empty value");
		VoltAssert(Type == Right->Type && "Cannot create binary for different types");

		if (auto IntType = Type.CastAs<IntegerType>())
			return CreateInteger(IntType, GetInt() & Right->GetInt(), CContext.MainArena);

		VoltUnreachable("Cannot apply operator and to non-integer type");
	}

	ExprResult *ExprResult::CreateBitOr(ExprResult *Right, CompilationContext &CContext) const
	{
		VoltAssert(!bIsEmpty && !Right->bIsEmpty && "Cannot create binary for empty value");
		VoltAssert(Type == Right->Type && "Cannot create binary for different types");

		if (auto IntType = Type.CastAs<IntegerType>())
			return CreateInteger(IntType, GetInt() | Right->GetInt(), CContext.MainArena);

		VoltUnreachable("Cannot apply operator or to non-integer type");
	}

	ExprResult *ExprResult::CreateBitXor(ExprResult *Right, CompilationContext &CContext) const
	{
		VoltAssert(!bIsEmpty && !Right->bIsEmpty && "Cannot create binary for empty value");
		VoltAssert(Type == Right->Type && "Cannot create binary for different types");

		if (auto IntType = Type.CastAs<IntegerType>())
			return CreateInteger(IntType, GetInt() ^ Right->GetInt(), CContext.MainArena);

		VoltUnreachable("Cannot apply operator xor to non-integer type");
	}

	ExprResult *ExprResult::CreateBitRShift(ExprResult *Right, CompilationContext &CContext) const
	{
		VoltAssert(!bIsEmpty && !Right->bIsEmpty && "Cannot create binary for empty value");
		VoltAssert(Type == Right->Type && "Cannot create binary for different types");

		if (auto IntType = Type.CastAs<IntegerType>())
			return CreateInteger(IntType, llvm::APSInt(
				GetInt().lshr(Right->GetInt()), !IntType->IsSigned()), CContext.MainArena);

		VoltUnreachable("Cannot apply operator shift to non-integer type");
	}

	ExprResult *ExprResult::CreateBitLShift(ExprResult *Right, CompilationContext &CContext) const
	{
		VoltAssert(!bIsEmpty && !Right->bIsEmpty && "Cannot create binary for empty value");
		VoltAssert(Type == Right->Type && "Cannot create binary for different types");

		if (auto IntType = Type.CastAs<IntegerType>())
			return CreateInteger(IntType, llvm::APSInt(
				GetInt().shl(Right->GetInt()), IntType->IsSigned()), CContext.MainArena);

		VoltUnreachable("Cannot apply operator shift to non-integer type");
	}

	ExprResult* ExprResult::CreateNeg(CompilationContext &CContext) const
	{
		if (bIsEmpty)
			VoltUnreachable("Cannot create unary for empty value");

		if (Type->IsSignedIntegerType())
			return CreateInteger(Type, -GetInt(), CContext.MainArena);

		if (Type->IsFloatingPointType())
			return CreateFloat(Type, -GetFloat(), CContext.MainArena);

		return nullptr;
	}

	ExprResult* ExprResult::CreateBitNot(CompilationContext &CContext) const
	{
		if (bIsEmpty)
			VoltUnreachable("Cannot create unary for empty value");

		if (Type->IsIntegerType())
			return CreateInteger(Type, ~GetInt(), CContext.MainArena);

		return nullptr;
	}

	ExprResult* ExprResult::CreateNot(CompilationContext &CContext)
	{
		DataType* BoolTy = CContext.GetBoolType();
		ExprResult* BoolValue = ImplicitCast(BoolTy, CContext);
		if (!BoolValue) return nullptr;

		if (BoolValue == this)
			return CreateBool(BoolTy, !GetBool(), CContext.MainArena);

		BoolValue->Storage.Set(!BoolValue->GetBool());
		return BoolValue;
	}

	ExprResult* ExprResult::CastBooleanTo(QualType To, bool Explicit, CompilationContext& CContext)
	{
		if (To == Type)
			return this;

		if (!Explicit)
			return nullptr;

		Arena& MainArena = CContext.MainArena;

		switch (To->GetCategory())
		{
			case TypeCategory::Char:
				return CreateChar(To, static_cast<char>(GetBool()), MainArena);

			case TypeCategory::Integer:
				return CreateInteger(To, CreateAPInt(
					StaticCast<IntegerType>(To.GetType()), GetBool()), MainArena);

			case TypeCategory::FloatingPoint:
				return CreateFloat(To, CreateAPFloatFromInt(
					StaticCast<FloatingPointType>(To.GetType()), GetBool()), MainArena);

			default:
				return nullptr;
		}
	}

	ExprResult* ExprResult::CastCharTo(QualType To, bool Explicit, CompilationContext& CContext)
	{
		if (To == Type)
			return this;

		Arena& MainArena = CContext.MainArena;

		switch (To->GetCategory())
		{
			case TypeCategory::Boolean:
				return Explicit ? CreateBool(To, static_cast<bool>(GetChar()), MainArena) : nullptr;

			case TypeCategory::Char:
				return CreateChar(To, GetChar(), MainArena);

			case TypeCategory::Integer:
				return CreateInteger(To, CreateAPInt(
						StaticCast<IntegerType>(To.GetType()), GetChar()), MainArena);

			case TypeCategory::FloatingPoint:
				return CreateFloat(To, CreateAPFloatFromInt(
						StaticCast<FloatingPointType>(To.GetType()), GetChar()), MainArena);

			default:
				return nullptr;
		}
	}

	ExprResult* ExprResult::CastIntegerTo(QualType To, bool Explicit, CompilationContext &CContext)
	{
		if (To == Type)
			return this;

		Arena& MainArena = CContext.MainArena;

		switch (To->GetCategory())
		{
			case TypeCategory::Boolean:
				return Explicit ? CreateBool(To,
					Storage.As<llvm::APSInt>().getBoolValue(), MainArena) : nullptr;

			case TypeCategory::Char:
				return CreateChar(To, static_cast<char>(
					Storage.As<llvm::APSInt>().getRawData()[0]), MainArena);

			case TypeCategory::Integer:
				return CreateInteger(To, Storage.As<llvm::APSInt>().extOrTrunc(
					StaticCast<IntegerType>(To.GetType())->GetBitWidth()), MainArena);

			case TypeCategory::FloatingPoint:
				return CreateFloat(To, ConvertAPIntToAPFloat(Storage.As<llvm::APSInt>(),
					StaticCast<IntegerType>(Type.GetType()),
					StaticCast<FloatingPointType>(To.GetType())), MainArena);

			default:
				return nullptr;
		}
	}

	ExprResult* ExprResult::CastFloatTo(QualType To, bool Explicit, CompilationContext &CContext)
	{
		if (To == Type)
			return this;

		Arena& MainArena = CContext.MainArena;

		switch (To->GetCategory())
		{
			case TypeCategory::Boolean:
			{
				const llvm::APFloat& F = Storage.As<llvm::APFloat>();
				return Explicit ? CreateBool(To,
				F != llvm::APFloat::getZero(F.getSemantics()), MainArena) : nullptr;
			}

			case TypeCategory::Char:
			{
				bool IsExact;
				llvm::APSInt I(8, false);
				GetFloat().convertToInteger(I, llvm::APFloat::rmTowardZero, &IsExact);
				return CreateChar(To, static_cast<char>(I.getRawData()[0]), MainArena);
			}

			case TypeCategory::Integer:
			{
				auto* IntType = StaticCast<IntegerType>(To.GetType());

				bool IsExact;
				llvm::APSInt I(IntType->GetBitWidth(), !IntType->IsSigned());
				GetFloat().convertToInteger(I, llvm::APFloat::rmTowardZero, &IsExact);
				return CreateInteger(To, I, MainArena);
			}

			case TypeCategory::FloatingPoint:
			{
				auto* FPType = StaticCast<FloatingPointType>(To.GetType());

				bool LosesInfo;
				llvm::APFloat F = GetFloat();
				F.convert(FPType->GetFloatSemantics(), llvm::APFloat::rmNearestTiesToEven, &LosesInfo);
				return CreateFloat(To, F, MainArena);
			}
			default:
				return nullptr;
		}
	}
}