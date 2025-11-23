#include <iostream>
#include <vector>

struct Node
{
    int x;
    int y;
    float gCost;
    bool isObstacle;

    float Distance(const Node& other) const
    {
        return sqrt(pow(x - other.x, 2) + pow(y - other.y, 2));
    }

    bool operator==(const Node& other) const
    {
        return x == other.x && y == other.y;
    }
};

void AStarPathFinding(Node Graph[], int sizeX, int sizeY, Node& startNode, Node& goalNode)
{
    std::vector<Node*> openList;
    std::vector<Node*> closedList;
    openList.push_back(&startNode);
    startNode.gCost = 0;

    bool endFound = false;

    while (!openList.empty() && !endFound)
    {

        Node* currentNode = openList[0];
        float minCost = currentNode->Distance(goalNode);
        for (int i = 1; i < openList.size(); i++)
        {
            if ((openList[i]->Distance(goalNode) + openList[i]->gCost) < (minCost + currentNode->gCost))
            {
                currentNode = openList[i];
                minCost = openList[i]->Distance(goalNode);
            }
        }

        openList.erase(std::find(openList.begin(), openList.end(), currentNode));
        closedList.push_back(currentNode);
        
        for (int x = -1; x <= 1; x++)
        {
            for (int y = -1; y <= 1; y++)
            {
                if (x == 0 && y == 0) continue;
                
                int neighbourIndex = (currentNode->x + x) + (currentNode->y + y) * sizeX;

                if (neighbourIndex < sizeX * sizeY
                    && neighbourIndex >= 0
                    && !(x > 0 && (neighbourIndex % sizeX) == 0)
                    && !(x < 0 && (neighbourIndex % sizeX) == sizeX - 1)
                    )
                {
                    Node* neighbourNode = &Graph[neighbourIndex];
                    
                    if (!neighbourNode->isObstacle && std::find(closedList.begin(), closedList.end(), neighbourNode) == closedList.end())
                    {
                        if (neighbourNode == &goalNode)
                        {
                            closedList.push_back(neighbourNode);
                            endFound = true;
                        }
                        else
                        {
                            if (std::find(openList.begin(), openList.end(), neighbourNode) == openList.end())
                            {
                                openList.push_back(neighbourNode);
                                neighbourNode->gCost = currentNode->gCost + 1;
                            }
                        }
                    }
                }
            }
        }
    }

    std::vector<Node*> path;

    if (endFound)
    {
        bool pathFound = false;
        path.push_back(&goalNode);
        while (!pathFound)
        {
            Node* currentNode = path.back();

            Node* nextNode;
            float minCost = -1;
            
            for (int x = -1; x <= 1; x++)
            {
                for (int y = -1; y <= 1; y++)
                {
                    if (x == 0 && y == 0) continue;
                
                    int neighbourIndex = (currentNode->x + x) + (currentNode->y + y) * sizeX;
                    
                    if (neighbourIndex < sizeX * sizeY
                        && neighbourIndex >= 0
                        && !(x > 0 && (neighbourIndex % sizeX) == 0)
                        && !(x < 0 && (neighbourIndex % sizeX) == sizeX - 1)
                        )
                    {
                        Node* neighbourNode = &Graph[neighbourIndex];

                        if (std::find(closedList.begin(), closedList.end(), neighbourNode) == closedList.end()) continue;
                        
                        if (neighbourNode->isObstacle || std::find(path.begin(), path.end(), neighbourNode) != path.end())
                        {
                            continue;
                        }
                        
                        if (minCost < 0 || (neighbourNode->Distance(goalNode) + neighbourNode->gCost) < minCost)
                        {
                            nextNode = neighbourNode;
                            minCost = neighbourNode->Distance(goalNode) + neighbourNode->gCost;
                        }
                    }
                }
            }

            if (minCost == -1)
            {
                break;
            }
            
            path.push_back(nextNode);
            if (nextNode == &startNode)
            {
                pathFound = true;
            }
        }
    }
    
    for (int i = 0; i < sizeX * sizeY; i++)
    {
        if (i % sizeX == 0)
        {
            std::cout << '\n';
        }
        else
        {
            std::cout << " ";
        }
        
        if (Graph[i].isObstacle)
        {
            std::cout << "O";
        }
        else if (Graph[i] == startNode)
        {
            std::cout << "S";
        }
        else if (Graph[i] == goalNode)
        {
            std::cout << "G";
        }
        else if (std::find(path.begin(), path.end(), &Graph[i]) != path.end())
        {
            std::cout << "P";
        }
        else if (std::find(closedList.begin(), closedList.end(), &Graph[i]) != closedList.end())
        {
            std::cout << "C";
        }
        else if (std::find(openList.begin(), openList.end(), &Graph[i]) != openList.end())
        {
            std::cout << "N";
        }
        else
        {
            std::cout << ".";
        }
    }
}

int main(int argc, char* argv[])
{
    Node grid[100];
    for (int i = 0; i < 100; i++)
    {
        if (i >= 40 && i <= 48)
        {
            grid[i].isObstacle = true;
        }
        else
        {
            grid[i].isObstacle = false;
        }
        grid[i].x = i % 10;
        grid[i].y = i / 10;
        grid[i].gCost = -1;
    }
    
    AStarPathFinding(grid, 10, 10, grid[5], grid[83]);
    
    return 0;
}