// const pairInt orderValToPos(const pairInt &vals) {return pairInt(dataToPos[vals.first], dataToPos[vals.second]);}
// const pairInt orderPosToVal(const pairInt &positions) {return pairInt(data[positions.first], data[positions.second]);}

// order(const order &o) 
// {
//     name = o.name; 
//     size = o.size; 
//     data = new int[size];
//     dataToPos = new int[size];
//     for (size_t i = 0; i < o.size; i++)
//     {
//         data[i] = o.data[i];
//         dataToPos[i] = o.dataToPos[i];
//     }
// };

//  struct division
//     {
//         pairInt leftTree;
//         pairInt rightTree;
//     };

//     pair<division, division> divideBoth(const pairInt &firstOrder, const pairInt &secondOrder)
//     {
// // Check wszystko

//         pair<division, division> div;

//         int root = max(ord[0].getRoot(firstOrder), ord[1].getRoot(secondOrder));

//         switch (ord[0].name[1])
//         {
//         case 'R':
//             break;
        
//         case 'N':
//             div.first.leftTree.second = ord[0].dataToPos[root]-1;
//             div.first.rightTree.first = ord[0].dataToPos[root]+1;
//             break;

//         case 'O':
//             throw("Something went wrong");
//         }
//         div.first.leftTree.first = firstOrder.first + (firstOrder.first == root);
//         div.first.rightTree.second = firstOrder.second - (firstOrder.second == root);


//         switch (ord[1].name[1])
//         {
//             case 'R':
//                 throw("Something went wrong");
            
//             case 'N':
//                 div.second.leftTree.second = ord[1].dataToPos[root]-1;
//                 div.second.rightTree.first = ord[1].dataToPos[root]+1;
//                 break;
                
//             case 'O':
//                 div.second.leftTree.second = ord[1].dataToPos[div.first.leftTree.first];
//                 div.second.rightTree.first = div.second.leftTree.second+1;
//         }
//         div.second.leftTree.first = secondOrder.first + (secondOrder.first == root);
//         div.second.leftTree.second = secondOrder.second - (secondOrder.second == root);

//         if (ord[0].name[1] == 'R')
//         {
//             div.first.leftTree.second = ord[0].dataToPos[div.second.leftTree.second];
//             div.first.rightTree.second = div.first.leftTree.second+1;
//         }

//         return div;
//     }