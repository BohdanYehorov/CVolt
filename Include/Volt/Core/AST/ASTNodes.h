//
// Created by bohdan on 14.12.25.
//

#ifndef CVOLT_ASTNODES_H
#define CVOLT_ASTNODES_H

#include "Volt/Core/Object/Object.h"
#include "Volt/Core/Parser/Operators/Operator.h"
#include "Volt/Core/Functions/Callee.h"
#include "Volt/Core/TypeDefs/TypeDefs.h"
#include "Volt/Core/Enums/NodeKind.h"
#include "Volt/ADT/Array.h"
#include <llvm/ADT/TinyPtrVector.h>
#include <llvm/ADT/APSInt.h>
#include <llvm/ADT/APFloat.h>
#include <string>
#include <algorithm>

namespace Volt
{
#define GENERATED_NODE_BODY(Obj, Base) \
    GENERATED_BODY(Obj, Base) \
    [[nodiscard]] virtual NodeKind GetNodeKind() const override { return NodeKind::Obj; }

    class SemaResult;
    class FunctionCallee;
    struct VarInfo;

    class ASTNode : public Object
    {
        GENERATED_BODY(ASTNode, Object)
    public:
        DataType* ExpectedType = nullptr;
        SemaResult* CompileTimeValue = nullptr;
        size_t Pos, Line, Column;
        ASTNode(size_t Pos, size_t Line, size_t Column)
            : Pos(Pos), Line(Line), Column(Column) {}

        [[nodiscard]] virtual NodeKind GetNodeKind() const = 0;
    };

    class SequenceNode : public ASTNode
    {
        GENERATED_NODE_BODY(SequenceNode, ASTNode);
    public:
        Array<ASTNode*> Statements;
        SequenceNode() : ASTNode(0, 0, 0) {}
    };

    class BlockNode : public ASTNode
    {
        GENERATED_NODE_BODY(BlockNode, ASTNode);
    public:
        Array<ASTNode*> Statements;
        BlockNode(size_t Pos, size_t Line, size_t Column) :
            ASTNode(Pos, Line, Column) {}
    };

    class ErrorNode : public ASTNode
    {
        GENERATED_NODE_BODY(ErrorNode, ASTNode);
    public:
        ErrorNode(size_t Pos, size_t Line, size_t Column) :
            ASTNode(Pos, Line, Column) {}
    };

    class IdentifierNode : public ASTNode
    {
        GENERATED_NODE_BODY(IdentifierNode, ASTNode);
    public:
        VarInfo* ResolvedVarInfo = nullptr;

        llvm::StringRef Value;
        IdentifierNode(llvm::StringRef Value, size_t Pos, size_t Line, size_t Column)
            : ASTNode(Pos, Line, Column), Value(Value) {}
    };

    class IntegerNode : public ASTNode
    {
        GENERATED_NODE_BODY(IntegerNode, ASTNode)
    public:
        size_t BitWidth;
        llvm::APSInt Value;
        bool IsSigned;
        IntegerNode(size_t BitWidth, llvm::APSInt&& Value, bool IsSigned,
            size_t Pos, size_t Line, size_t Column)
            : ASTNode(Pos, Line, Column), BitWidth(BitWidth),
            Value(std::move(Value)), IsSigned(IsSigned) {}
    };

    class FloatingPointNode : public ASTNode
    {
        GENERATED_NODE_BODY(FloatingPointNode, ASTNode)
    public:
        size_t BitWidth;
        llvm::APFloat Value;
        FloatingPointNode(size_t BitWidth, llvm::APFloat&& Value, size_t Pos, size_t Line, size_t Column)
            : ASTNode(Pos, Line, Column), BitWidth(BitWidth), Value(std::move(Value)) {}
    };

    class BoolNode : public ASTNode
    {
        GENERATED_NODE_BODY(BoolNode, ASTNode)
    public:
        bool Value;
        BoolNode(bool Value, size_t Pos, size_t Line, size_t Column)
            : ASTNode(Pos, Line, Column), Value(Value) {}
    };

    class CharNode : public ASTNode
    {
        GENERATED_NODE_BODY(CharNode, ASTNode)
    public:
        char Value;
        CharNode(char Value, size_t Pos, size_t Line, size_t Column)
            : ASTNode(Pos, Line, Column), Value(Value) {}
    };

    class StringNode : public ASTNode
    {
        GENERATED_NODE_BODY(StringNode, ASTNode)
    public:
        llvm::StringRef Value;
        StringNode(llvm::StringRef Value, size_t Pos, size_t Line, size_t Column)
            : ASTNode(Pos, Line, Column), Value(Value) {}
    };

    class ArrayNode : public ASTNode
    {
        GENERATED_NODE_BODY(ArrayNode, ASTNode)
    public:
        SmallVec16<ASTNode*> Elements;
        ArrayNode(SmallVec16<ASTNode*>&& Elements, size_t Pos, size_t Line, size_t Column)
            : ASTNode(Pos, Line, Column), Elements(std::move(Elements)) {}
    };

    class NullPointerNode : public ASTNode
    {
        GENERATED_NODE_BODY(NullPointerNode, ASTNode)
    public:
        NullPointerNode(size_t Pos, size_t Line, size_t Column)
            :  ASTNode(Pos, Line, Column) {}
    };

    class RefNode : public ASTNode
    {
        GENERATED_NODE_BODY(RefNode, ASTNode)
    public:
        ASTNode* Target;
        RefNode(ASTNode* Target, size_t Pos, size_t Line, size_t Column)
            : ASTNode(Pos, Line, Column), Target(Target) {}
    };

    class UnrefNode : public ASTNode
    {
        GENERATED_NODE_BODY(UnrefNode, ASTNode)
    public:
        ASTNode* Target;
        UnrefNode(ASTNode* Target, size_t Pos, size_t Line, size_t Column)
            : ASTNode(Pos, Line, Column), Target(Target) {}
    };

    class UnaryOpNode : public ASTNode
    {
        GENERATED_NODE_BODY(UnaryOpNode, ASTNode)
    public:
        OperatorType Type;
        ASTNode* Operand;
        UnaryOpNode(OperatorType Type, ASTNode* Operand,
            size_t Pos, size_t Line, size_t Column)
            : ASTNode(Pos, Line, Column), Type(Type), Operand(Operand) {}
    };

    class PrefixOpNode : public UnaryOpNode
    {
        GENERATED_NODE_BODY(PrefixOpNode, UnaryOpNode)
    public:
        PrefixOpNode(OperatorType Type, ASTNode* Operand,
            size_t Pos, size_t Line, size_t Column)
            : UnaryOpNode(Type, Operand, Pos, Line, Column) {}
    };

    class SuffixOpNode : public UnaryOpNode
    {
        GENERATED_NODE_BODY(SuffixOpNode, UnaryOpNode)
    public:
        SuffixOpNode(OperatorType Type, ASTNode* Operand,
            size_t Pos, size_t Line, size_t Column)
            : UnaryOpNode(Type, Operand, Pos, Line, Column) {}
    };

    class BinaryOpNode : public ASTNode
    {
        GENERATED_NODE_BODY(BinaryOpNode, ASTNode)
    public:
        DataType* LeftOperandType = nullptr;
        DataType* RightOperandType = nullptr;

        OperatorType Type;
        ASTNode* Left;
        ASTNode* Right;
        BinaryOpNode(OperatorType Type, ASTNode* Left, ASTNode* Right,
            size_t Pos, size_t Line, size_t Column)
            : ASTNode(Pos, Line, Column), Type(Type), Left(Left), Right(Right) {}
    };

    class ComparisonNode : public BinaryOpNode
    {
        GENERATED_NODE_BODY(ComparisonNode, BinaryOpNode)
    public:
        ComparisonNode(OperatorType Type, ASTNode* Left, ASTNode* Right,
            size_t Pos, size_t Line, size_t Column)
            : BinaryOpNode(Type, Left, Right, Pos, Line, Column) {}
    };

    class LogicalNode : public BinaryOpNode
    {
        GENERATED_NODE_BODY(LogicalNode, BinaryOpNode)
    public:
        LogicalNode(OperatorType Type, ASTNode* Left, ASTNode* Right,
            size_t Pos, size_t Line, size_t Column)
            : BinaryOpNode(Type, Left, Right, Pos, Line, Column) {}
    };

    class AssignmentNode : public BinaryOpNode
    {
        GENERATED_NODE_BODY(AssignmentNode, BinaryOpNode)
    public:
        AssignmentNode(OperatorType Type, ASTNode* Left, ASTNode* Right,
            size_t Pos, size_t Line, size_t Column)
            : BinaryOpNode(Type, Left, Right, Pos, Line, Column) {}
    };

    class CallNode : public ASTNode
    {
        GENERATED_NODE_BODY(CallNode, ASTNode)
    public:
        CalleeBase* ResolvedCallee = nullptr;

        ASTNode* Callee;
        ArgsVector<ASTNode*> Arguments;
        CallNode(ASTNode* Callee, ArgsVector<ASTNode*>&& Arguments, size_t Pos, size_t Line, size_t Column)
            : ASTNode(Pos, Line, Column), Callee(Callee), Arguments(std::move(Arguments)) {}
    };

    class SubscriptNode : public ASTNode
    {
        GENERATED_NODE_BODY(SubscriptNode, ASTNode)
    public:
        DataType* TargetType = nullptr;

        ASTNode* Target;
        ASTNode* Index;
        SubscriptNode(ASTNode* Target, ASTNode* Index,
            size_t Pos, size_t Line, size_t Column)
            : ASTNode(Pos, Line, Column), Target(Target), Index(Index) {}
    };

    class SizeOfNode : public ASTNode
    {
        GENERATED_NODE_BODY(SizeOfNode, ASTNode)
    public:
        ASTNode* Target;

        SizeOfNode(ASTNode* Target, size_t Pos, size_t Line, size_t Column)
            : ASTNode(Pos, Line, Column), Target(Target) {}
    };

    class AlignOfNode : public ASTNode
    {
        GENERATED_NODE_BODY(AlignOfNode, ASTNode)
    public:
        ASTNode* Target;

        AlignOfNode(ASTNode* Target, size_t Pos, size_t Line, size_t Column)
            : ASTNode(Pos, Line, Column), Target(Target) {}
    };

    class DataTypeNodeBase : public ASTNode
    {
        GENERATED_NODE_BODY(DataTypeNodeBase, ASTNode)
    public:
        DataType* ResolvedType = nullptr;

        DataTypeNodeBase(size_t Pos, size_t Line, size_t Column)
            : ASTNode(Pos, Line, Column) {}
    };

    class QualTypeNode : public DataTypeNodeBase
    {
        GENERATED_NODE_BODY(QualTypeNode, DataTypeNodeBase)
    public:
        DataTypeNodeBase* Type;
        UInt32 Quals;

        QualTypeNode(DataTypeNodeBase* Type, UInt32 Quals, size_t Pos, size_t Line, size_t Column)
            : DataTypeNodeBase(Pos, Line, Column), Type(Type), Quals(Quals) {}
    };

    class PrimitiveTypeNode : public DataTypeNodeBase
    {
        GENERATED_NODE_BODY(PrimitiveTypeNode, DataTypeNodeBase)
    public:
        PrimitiveDataType* Type;
        PrimitiveTypeNode(PrimitiveDataType* Type, size_t Pos, size_t Line, size_t Column)
            : DataTypeNodeBase(Pos, Line, Column), Type(Type) {}
    };

    class DerivedTypeNode : public DataTypeNodeBase
    {
        GENERATED_NODE_BODY(DerivedTypeNode, DataTypeNodeBase)
    public:
        DataTypeNodeBase* BaseType;

        DerivedTypeNode(DataTypeNodeBase* BaseType, size_t Pos, size_t Line, size_t Column)
            : DataTypeNodeBase(Pos, Line, Column), BaseType(BaseType) {}
    };

    class PointerTypeNode : public DerivedTypeNode
    {
        GENERATED_NODE_BODY(PointerTypeNode, DerivedTypeNode)
    public:
        PointerTypeNode(DataTypeNodeBase* BaseType, size_t Pos, size_t Line, size_t Column)
            : DerivedTypeNode(BaseType, Pos, Line, Column) {}
    };

    class ReferenceTypeNode : public DerivedTypeNode
    {
        GENERATED_NODE_BODY(ReferenceTypeNode, DerivedTypeNode)
    public:
        ReferenceTypeNode(DataTypeNodeBase* BaseType, size_t Pos, size_t Line, size_t Column)
            : DerivedTypeNode(BaseType, Pos, Line, Column) {}
    };

    class ArrayTypeNode : public DerivedTypeNode
    {
        GENERATED_NODE_BODY(ArrayTypeNode, DerivedTypeNode)
    public:
        ASTNode* Length;
        ArrayTypeNode(DataTypeNodeBase* BaseType, ASTNode* Length, size_t Pos, size_t Line, size_t Column)
            : DerivedTypeNode(BaseType, Pos, Line, Column), Length(Length) {}
    };

    class ClassTypeNode : public DataTypeNodeBase
    {
        GENERATED_NODE_BODY(ClassTypeNode, DataTypeNodeBase)
    public:
        llvm::StringRef Name;
        ClassTypeNode(llvm::StringRef Name, size_t Pos, size_t Line, size_t Column)
            : DataTypeNodeBase(Pos, Line, Column), Name(Name) {}
    };

    class TypeOfNode : public DataTypeNodeBase
    {
        GENERATED_NODE_BODY(TypeOfNode, DataTypeNodeBase)
    public:
        ASTNode* Target;

        TypeOfNode(ASTNode* Target, size_t Pos, size_t Line, size_t Column)
            : DataTypeNodeBase(Pos, Line, Column), Target(Target) {}
    };

    class ConstructNode : public ASTNode
    {
        GENERATED_NODE_BODY(ConstructNode, ASTNode)
    public:
        CalleeBase* ResolvedCallee = nullptr;

        ClassTypeNode* Type;
        SmallVec4<ASTNode*> Args;

        ConstructNode(ClassTypeNode* Type, SmallVec4<ASTNode*> Args, size_t Pos, size_t Line, size_t Column)
            : ASTNode(Pos, Line, Column), Type(Type), Args(std::move(Args)) {}
    };

    class ExplicitCastNode : public ASTNode
    {
        GENERATED_NODE_BODY(ExplicitCastNode, ASTNode)
    public:
        DataTypeNodeBase* Type;
        ASTNode* Target;
        bool IsBitCast = false;

        ExplicitCastNode(DataTypeNodeBase* Type, ASTNode* Value, bool IsBitCast,
            size_t Pos, size_t Line, size_t Column)
            : ASTNode(Pos, Line, Column),
            Type(Type), Target(Value), IsBitCast(IsBitCast) {}
    };

    class VariableNodeBase : public ASTNode
    {
        GENERATED_NODE_BODY(VariableNodeBase, ASTNode)
    public:
        VarInfo* ResolvedVarInfo = nullptr;

        DataTypeNodeBase* Type;
        llvm::StringRef Name;

        VariableNodeBase(DataTypeNodeBase* Type, llvm::StringRef Name,
            size_t Pos, size_t Line, size_t Column)
            : ASTNode(Pos, Line, Column), Type(Type), Name(Name) {}
    };

    class VariableNode : public VariableNodeBase
    {
        GENERATED_NODE_BODY(VariableNode, VariableNodeBase)
    public:
        FunctionCallee* ResolvedConstructor = nullptr;

        ASTNode* Value;
        VariableNode(DataTypeNodeBase* Type, llvm::StringRef Name, ASTNode* Value,
            size_t Pos, size_t Line, size_t Column)
            : VariableNodeBase(Type, Name, Pos, Line, Column), Value(Value) {}
    };

    class VariableConstructNode : public VariableNodeBase
    {
        GENERATED_NODE_BODY(VariableConstructNode, VariableNodeBase)
    public:
        FunctionCallee* ResolvedCallee = nullptr;

        ArgsVector<ASTNode*> Arguments;
        VariableConstructNode(DataTypeNodeBase* Type, llvm::StringRef Name,
            ArgsVector<ASTNode*>&& Args, size_t Pos, size_t Line, size_t Column)
            : VariableNodeBase(Type, Name, Pos, Line, Column), Arguments(std::move(Args)) {}
    };

    class ParamNode : public VariableNodeBase
    {
        GENERATED_NODE_BODY(ParamNode, VariableNodeBase)
    public:
        ASTNode* DefaultValue;
        ParamNode(DataTypeNodeBase* Type, llvm::StringRef Name, ASTNode* Value,
            size_t Pos, size_t Line, size_t Column)
            : VariableNodeBase(Type, Name, Pos, Line, Column), DefaultValue(Value) {}
    };

    class FunctionNodeBase : public ASTNode
    {
        GENERATED_NODE_BODY(FunctionNodeBase, ASTNode)
    public:
        CalleeBase* ResolvedCallee = nullptr;
        VarInfo* ResolvedThisParamVarInfo = nullptr;

        ArgsVector<ParamNode*> Params;
        BlockNode* Body;
        FunctionNodeBase(ArgsVector<ParamNode*>&& Params, BlockNode* Body,
            size_t Pos, size_t Line, size_t Column)
            : ASTNode(Pos, Line, Column), Params(Params), Body(Body) {}
    };

    class FunctionNode : public FunctionNodeBase
    {
        GENERATED_NODE_BODY(FunctionNode, FunctionNodeBase)
    public:
        DataTypeNodeBase* ReturnType;
        llvm::StringRef Name;
        FunctionNode(DataTypeNodeBase* Type, llvm::StringRef Name,
            ArgsVector<ParamNode*>&& Params, BlockNode* Body,
            size_t Pos, size_t Line, size_t Column)
            : FunctionNodeBase(std::move(Params), Body, Pos, Line, Column),
            ReturnType(Type), Name(Name) {}
    };

    class ConstructorNode : public FunctionNodeBase
    {
        GENERATED_NODE_BODY(ConstructorNode, FunctionNodeBase)
    public:
        ConstructorNode(ArgsVector<ParamNode*>&& Params,
            BlockNode* Body, size_t Pos, size_t Line, size_t Column)
            : FunctionNodeBase(std::move(Params), Body, Pos, Line, Column) {}
    };

    class ReturnNode : public ASTNode
    {
        GENERATED_NODE_BODY(ReturnNode, ASTNode)
    public:
        ASTNode* ReturnValue;
        ReturnNode(ASTNode* ReturnValue, size_t Pos, size_t Line, size_t Column)
            : ASTNode(Pos, Line, Column), ReturnValue(ReturnValue) {}
    };

    class FieldNode : public ASTNode
    {
        GENERATED_NODE_BODY(FieldNode, ASTNode)
    public:
        DataTypeNodeBase* Type;
        llvm::StringRef Name;
        bool IsImplemented;

        FieldNode(DataTypeNodeBase* Type, llvm::StringRef Name, bool IsImplemented,
            size_t Pos, size_t Line, size_t Column)
            : ASTNode(Pos, Line, Column), Type(Type),
            Name(Name), IsImplemented(IsImplemented) {}
    };

    class ClassNode : public ASTNode
    {
        GENERATED_NODE_BODY(ClassNode, ASTNode)
    public:
        llvm::StringRef Name;
        SmallVec4<FieldNode*> Fields;
        SmallVec4<FunctionNode*> Methods;
        SmallVec4<ConstructorNode*> Constructors;

        ClassNode(llvm::StringRef Name, SmallVec4<FieldNode*>&& Fields,
            SmallVec4<FunctionNode*>&& Methods,
            SmallVec4<ConstructorNode*>&& Constructors
            , size_t Pos, size_t Line, size_t Column)
            : ASTNode(Pos, Line, Column), Name(Name),
            Fields(std::move(Fields)), Methods(std::move(Methods)),
            Constructors(std::move(Constructors)) {}
    };

    class MemberAccessNode : public ASTNode
    {
        GENERATED_NODE_BODY(MemberAccessNode, ASTNode)
    public:
        size_t ResolvedMemberIndex = 0;
        ASTNode* Target;
        ASTNode* Member;

        MemberAccessNode(ASTNode* Target, ASTNode* Member, size_t Pos, size_t Line, size_t Column)
            : ASTNode(Pos, Line, Column), Target(Target), Member(Member) {}
    };

    class IfNode : public ASTNode
    {
        GENERATED_NODE_BODY(IfNode, ASTNode)
    public:
        ASTNode* Condition;
        ASTNode* Branch;
        ASTNode* ElseBranch;
        IfNode(ASTNode* Condition, ASTNode* Branch, ASTNode* ElseBranch,
            size_t Pos, size_t Line, size_t Column)
            : ASTNode(Pos, Line, Column), Condition(Condition),
            Branch(Branch), ElseBranch(ElseBranch) {}
    };

    class WhileNode : public ASTNode
    {
        GENERATED_NODE_BODY(WhileNode, ASTNode)
    public:
        ASTNode* Condition;
        ASTNode* Branch;
        WhileNode(ASTNode* Condition, ASTNode* Branch,
            size_t Pos, size_t Line, size_t Column)
            : ASTNode(Pos, Line, Column),
            Condition(Condition), Branch(Branch) {}
    };

    class ForNode : public ASTNode
    {
        GENERATED_NODE_BODY(ForNode, ASTNode)
    public:
        ASTNode* Initialization;
        ASTNode* Condition;
        ASTNode* Iteration;
        ASTNode* Body;
        ForNode(ASTNode* Initialization, ASTNode* Condition, ASTNode* Iteration,
            ASTNode* Body, size_t Pos, size_t Line, size_t Column)
            : ASTNode(Pos, Line, Column), Initialization(Initialization),
            Condition(Condition), Iteration(Iteration), Body(Body) {}
    };

    class BreakNode : public ASTNode
    {
        GENERATED_NODE_BODY(BreakNode, ASTNode)
    public:
        BreakNode(size_t Pos, size_t Line, size_t Column)
            : ASTNode(Pos, Line, Column) {}
    };

    class ContinueNode : public ASTNode
    {
        GENERATED_NODE_BODY(ContinueNode, ASTNode)
    public:
        ContinueNode(size_t Pos, size_t Line, size_t Column)
            : ASTNode(Pos, Line, Column) {}
    };
}
#endif //CVOLT_ASTNODES_H