//
// Created by bohdan on 28.01.26.
//

#ifndef CVOLT_ExprResult_H
#define CVOLT_ExprResult_H

#include "Volt/Core/Object/Object.h"
#include "Volt/Core/Types/DataType.h"
#include "Volt/Core/Memory/Arena.h"
#include "Volt/Core/CompilationContext/CompilationContext.h"
#include "Volt/Core/Memory/AlignedStorage.h"
#include "Volt/Support/ErrorHandling.h"
#include "SemaResult.h"
#include <llvm/ADT/APSInt.h>

namespace Volt
{
	class ExprAddress;

	class ExprResult : public SemaResult
	{
		GENERATED_BODY(ExprResult, SemaResult)
	public:
		static ExprResult* CreateRaw(CompilationContext& CContext);
		static ExprResult* CreateInteger(QualType IntType, const llvm::APSInt& Integer, Arena& MainArena);
		static ExprResult* CreateFloat(QualType FloatType, const llvm::APFloat& Float, Arena& MainArena);
		static ExprResult* CreateBool(QualType BoolType, bool Bool, Arena& MainArena);
		static ExprResult* CreateChar(QualType CharType, char Char, Arena& MainArena);
		static ExprResult* CreatePointer(QualType PointerType, ExprAddress* Pointer, Arena& MainArena);
		static ExprResult* CreateEmpty(QualType Type, Arena& MainArena);

		template <typename T>
		static ExprResult* CreateFromType(QualType Type, const T& Value, Arena& TypesArena);

	private:
		AlignedStorage<llvm::APSInt, char, bool, llvm::APFloat, ExprAddress*> Storage;
		bool bIsEmpty = true;

	public:
		~ExprResult();

		[[nodiscard]] const llvm::APSInt& GetInt() const
		{
			VoltAssert(!bIsEmpty);
			VoltAssert(Type->IsIntegerType());
			return Storage.As<llvm::APSInt>();
		}

		[[nodiscard]] const llvm::APSInt& GetUInt() const
		{
			VoltAssert(!bIsEmpty);
			VoltAssert(Type->IsUnsignedIntegerType());
			return Storage.As<llvm::APSInt>();
		}

		[[nodiscard]] const llvm::APFloat& GetFloat() const
		{
			VoltAssert(!bIsEmpty);
			VoltAssert(Type->IsFloatingPointType());
			return Storage.As<llvm::APFloat>();
		}

		[[nodiscard]] bool GetBool() const
		{
			VoltAssert(!bIsEmpty);
			VoltAssert(Type->IsBoolType());
			return Storage.As<bool>();
		}

		[[nodiscard]] char GetChar() const
		{
			VoltAssert(!bIsEmpty);
			VoltAssert(Type->IsCharType());
			return Storage.As<char>();
		}

		[[nodiscard]] ExprAddress* GetPointer() const
		{
			VoltAssert(!bIsEmpty);
			VoltAssert(Type->IsPointerType());
			return Storage.As<ExprAddress*>();
		}

		[[nodiscard]] bool IsEmpty() const { return bIsEmpty; }

		ExprResult* ImplicitCast(QualType To, CompilationContext& CContext)
		{
			return CastTo(To, false, CContext);
		}

		ExprResult* ExplicitCast(QualType To, CompilationContext& CContext)
		{
			return CastTo(To, true, CContext);
		}

		ExprResult* CastTo(QualType To, bool Explicit, CompilationContext& CContext);

		ExprResult* CreateCmp(ExprResult* Right, OperatorType Op, CompilationContext& CContext) const;

		ExprResult* CreateAdd(ExprResult* Right, CompilationContext& CContext) const;
		ExprResult* CreateSub(ExprResult* Right, CompilationContext& CContext) const;
		ExprResult* CreateMul(ExprResult* Right, CompilationContext& CContext) const;
		ExprResult* CreateDiv(ExprResult* Right, CompilationContext& CContext) const;
		ExprResult* CreateMod(ExprResult* Right, CompilationContext& CContext) const;
		ExprResult* CreateBitAnd(ExprResult* Right, CompilationContext& CContext) const;
		ExprResult* CreateBitOr(ExprResult* Right, CompilationContext& CContext) const;
		ExprResult* CreateBitXor(ExprResult* Right, CompilationContext& CContext) const;
		ExprResult* CreateBitRShift(ExprResult* Right, CompilationContext& CContext) const;
		ExprResult* CreateBitLShift(ExprResult* Right, CompilationContext& CContext) const;

		ExprResult* CreateNeg(CompilationContext& CContext) const;
		ExprResult* CreateBitNot(CompilationContext& CContext) const;
		ExprResult* CreateNot(CompilationContext& CContext);

	private:
		ExprResult* CastBooleanTo(QualType To, bool Explicit, CompilationContext& CContext);
		ExprResult* CastCharTo(QualType To, bool Explicit, CompilationContext& CContext);
		ExprResult* CastIntegerTo(QualType To, bool Explicit, CompilationContext& CContext);
		ExprResult* CastFloatTo(QualType To, bool Explicit, CompilationContext& CContext);

		template <typename Func>
		ExprResult* CreateBinaryForIntFloat(
			ExprResult* Right, Func Fun, CompilationContext& CContext) const;

		template <typename Func>
		ExprResult* CreateBinaryForInt(
			ExprResult* Right, Func Fun, CompilationContext& CContext) const;

		template <typename T>
		static llvm::APSInt CreateAPInt(IntegerType* Type, T Value)
		{
			return llvm::APSInt(llvm::APInt(Type->GetBitWidth(), Value), !Type->IsSigned());
		}

		template <typename T>
		static std::enable_if_t<std::numeric_limits<T>::is_integer, llvm::APFloat>
		CreateAPFloatFromInt(FloatingPointType* Type, T Value)
		{
			bool IsSigned = std::numeric_limits<T>::is_signed;
			llvm::APFloat F(Type->GetFloatSemantics());
			F.convertFromAPInt(llvm::APInt(Type->GetBitWidth(),
				Value), IsSigned, llvm::APFloat::rmNearestTiesToEven);
			return F;
		}

		static llvm::APFloat ConvertAPIntToAPFloat(const llvm::APSInt& Int, IntegerType* From, FloatingPointType* To)
		{
			llvm::APFloat F(To->GetFloatSemantics());
			F.convertFromAPInt(Int, From->IsSigned(), llvm::APFloat::rmNearestTiesToEven);
			return F;
		}
	};

	template<typename T>
	ExprResult *ExprResult::CreateFromType(QualType Type, const T& Value, Arena &TypesArena)
	{
		switch (Type->GetCategory())
		{
			case TypeCategory::Integer:
			{
				auto* IntType = StaticCast<IntegerType>(Type.GetType());
				return CreateInteger(Type, llvm::APSInt(
					llvm::APInt(IntType->GetBitWidth(), Value), !IntType->IsSigned()), TypesArena);
			}
			case TypeCategory::FloatingPoint:
			{
				auto* FPType = StaticCast<FloatingPointType>(Type.GetType());
				return CreateFloat(Type, llvm::APFloat(FPType->GetFloatSemantics(), Value), TypesArena);
			}
			case TypeCategory::Boolean:
				return CreateBool(Type, Value, TypesArena);
			case TypeCategory::Char:
				return CreateChar(Type, Value, TypesArena);
			default:
				return nullptr;
		}
	}

	template<typename Func>
	ExprResult *ExprResult::CreateBinaryForIntFloat(ExprResult *Right, Func Fun,
		CompilationContext &CContext) const
	{
		if (bIsEmpty)
			VoltUnreachable("Cannot create binary for empty value");

		if (Type != Right->Type)
			VoltUnreachable("Cannot create binary for different types");

		if (auto IntType = Type.CastAs<IntegerType>())
		{
			if (IntType->IsSigned())
				return CreateInteger(Type, Fun(GetInt(), Right->GetInt()), CContext.MainArena);

			return CreateInteger(Type, Fun(GetUInt(), Right->GetUInt()), CContext.MainArena);
		}

		if (Type->IsFloatingPointType())
			return CreateFloat(Type, Fun(GetFloat(), Right->GetFloat()), CContext.MainArena);

		return nullptr;
	}

	template<typename Func>
	ExprResult *ExprResult::CreateBinaryForInt(
		ExprResult *Right, Func Fun, CompilationContext &CContext) const
	{
		if (bIsEmpty)
			VoltUnreachable("Cannot create binary for empty value");

		if (Type != Right->Type)
			VoltUnreachable("Cannot create binary for different types");

		if (auto IntType = Type.CastAs<IntegerType>())
		{
			if (IntType->IsSigned())
				return CreateInteger(Type, Fun(GetInt(), Right->GetInt()), CContext.MainArena);

			return CreateInteger(Type, Fun(GetUInt(), Right->GetUInt()), CContext.MainArena);
		}

		return nullptr;
	}
}

#endif //CVOLT_ExprResult_H