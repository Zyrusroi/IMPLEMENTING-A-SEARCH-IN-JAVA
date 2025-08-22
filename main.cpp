package myPackage;

import java.util.*;

public class IMPLEMENTINGAStarSEARCHINJAVA {

    static int[][] grid = {
        {0, 0, 0, 0, 0},
        {0, 0, 1, 0, 0},
        {0, 0, 1, 0, 0},
        {0, 1, 0, 0, 0},
        {0, 0, 0, 0, 0}
    };
    static int ROWS = 5, COLS = 5;

    static List<Node> findPath(Node start, Node goal) {
        PriorityQueue<Node> openSet = new PriorityQueue<>();
        Set<Node> closedSet = new HashSet<>();
        start.gCost = 0;// Setting Up start's gCost
        start.hCost = Math.abs(start.x - goal.x) + Math.abs(start.y - goal.y); // Setting Up start's hCost
        openSet.add(start); // Adding Start to openSet

        while (!openSet.isEmpty()) {
            Node current = openSet.poll();

            if (current.equals(goal)) {
                List<Node> path = new ArrayList<>();
                while (current != null) {
                    path.add(current);
                    current = current.parent;
                }
                Collections.reverse(path);
                return path;
            }

            closedSet.add(current);
            
            for (int[] dir : new int[][]{{1, 0}, {-1, 0}, {0, 1}, {0, -1}}) {
                int nx = current.x + dir[0], ny = current.y + dir[1];
                
                if (nx >= 0 && nx < ROWS && ny >= 0 && ny < COLS && grid[nx][ny] == 0) { // adding ny >= 0 for not moving to negative number.
                    Node neighbor = new Node(nx, ny);
                    
                    if (closedSet.contains(neighbor)) {
                        continue;
                    }

                    double tentativeG = current.gCost + 1;
                    boolean better = false;
                    if (!openSet.contains(neighbor)) {
                        neighbor.hCost = Math.abs(nx - goal.x) + Math.abs(ny - goal.y);
                        better = true;
                    } else if (tentativeG < neighbor.gCost) {
                        better = true;
                    }

                    if (better) {
                        neighbor.gCost = tentativeG;
                        neighbor.parent = current;
                        openSet.add(neighbor);
                    }

                }
            }
        }
        return null;
    }
//    Printing 5x5 grid
    public static void grid() {
        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 5; j++) {
                System.out.print(grid[i][j] + " ");
            }
            System.out.println();
        }

    }

    public static void main(String[] args) {
        Node start = new Node(0, 0);
        Node goal = new Node(4, 4);
        List<Node> path = findPath(start, goal);

        grid();// Calling grid method

        if (path != null) {
            System.out.println("Path found:");
            for (Node n : path) {
                System.out.println("(" + n.x + ", " + n.y + ")");
            }
        } else {
            System.out.println("No path found");
        }
    }

}
