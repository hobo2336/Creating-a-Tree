
#include <iostream>
#include <string>
#include <vector>
#include <memory>

using namespace std;

class TreeNode
{
public:
    string name;
    vector<unique_ptr<TreeNode>> children;

    TreeNode(string nodeName)
    {
        name = nodeName;
    }

    TreeNode* addChild(string childName)
    {
        children.push_back(make_unique<TreeNode>(childName));
        return children.back().get();
    }
};

class Tree
{
private:
    unique_ptr<TreeNode> root;

    void prettyPrintHelper(TreeNode* node, string prefix, bool isLast, bool isRoot)
    {
        if (node == nullptr)
            return;

        if (isRoot)
            cout << node->name << endl;
        else
            cout << prefix << (isLast ? "\\-- " : "|-- ") << node->name << endl;

        for (size_t i = 0; i < node->children.size(); i++)
        {
            string newPrefix = prefix;

            if (!isRoot)
                newPrefix += (isLast ? "    " : "|   ");

            prettyPrintHelper(
                node->children[i].get(),
                newPrefix,
                i == node->children.size() - 1,
                false
            );
        }
    }

public:
    Tree(string rootName)
    {
        root = make_unique<TreeNode>(rootName);
    }

    TreeNode* getRoot()
    {
        return root.get();
    }

    TreeNode* addChild(TreeNode* parent, string childName)
    {
        if (parent == nullptr)
            return nullptr;

        return parent->addChild(childName);
    }

    void prettyPrint()
    {
        prettyPrintHelper(root.get(), "", true, true);
    }
};

int main()
{
    Tree collegeTree("Course Plan");

    TreeNode* generalEducation =
        collegeTree.addChild(collegeTree.getRoot(), "General Education");

    TreeNode* computerScience =
        collegeTree.addChild(collegeTree.getRoot(), "Computer Science");

    TreeNode* electives =
        collegeTree.addChild(collegeTree.getRoot(), "Electives");

    TreeNode* english =
        collegeTree.addChild(generalEducation, "English");

    TreeNode* mathematics =
        collegeTree.addChild(generalEducation, "Mathematics");

    TreeNode* science =
        collegeTree.addChild(generalEducation, "Science");

    collegeTree.addChild(generalEducation, "Social Science");

    collegeTree.addChild(english, "Composition I");
    collegeTree.addChild(english, "Composition II");

    collegeTree.addChild(mathematics, "College Algebra");
    collegeTree.addChild(mathematics, "Statistics");

    collegeTree.addChild(science, "Biology");
    collegeTree.addChild(science, "Chemistry");

    TreeNode* programming =
        collegeTree.addChild(computerScience, "Programming");

    TreeNode* computerSystems =
        collegeTree.addChild(computerScience, "Computer Systems");

    TreeNode* dataStructures =
        collegeTree.addChild(computerScience, "Data Structures");

    collegeTree.addChild(programming, "C++ Basics");
    collegeTree.addChild(programming, "Object-Oriented Programming");

    collegeTree.addChild(computerSystems, "Computer Hardware");
    collegeTree.addChild(computerSystems, "Operating Systems");

    collegeTree.addChild(dataStructures, "Linked Lists");
    collegeTree.addChild(dataStructures, "Trees");
    collegeTree.addChild(dataStructures, "Queues and Stacks");

    collegeTree.addChild(electives, "Public Speaking");
    collegeTree.addChild(electives, "Art Appreciation");

    collegeTree.prettyPrint();

    return 0;
}
