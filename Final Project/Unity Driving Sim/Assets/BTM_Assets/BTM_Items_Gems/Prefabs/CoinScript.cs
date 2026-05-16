using UnityEngine;

public class Coin : MonoBehaviour
{
    // 1 coin = 1 point
    public int coinValue = 1;

    private void OnTriggerEnter(Collider other)
    {
        // collision logic (if player tag or rigidbody of player tag collides with the coin execute the if statement
        if (other.CompareTag("Player") || (other.attachedRigidbody != null && other.attachedRigidbody.CompareTag("Player")))
        {
            // 1. Find the GameManager and trigger the CollectCoin function
            //find game manager and trigger collect coin
            FindFirstObjectByType<GameManager>().CollectCoin();

            // destroy coin
            Destroy(gameObject);
        }
    }
}