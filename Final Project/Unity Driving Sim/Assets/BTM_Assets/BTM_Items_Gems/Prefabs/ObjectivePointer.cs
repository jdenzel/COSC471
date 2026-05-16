using UnityEngine;

public class ObjectivePointer : MonoBehaviour
{
    public string targetTag = "Coin"; // tag we look fore
    public float rotationSpeed = 5f;

    void Update()
    {
        GameObject nearestCoin = FindNearestCoin();

        if (nearestCoin != null)
        {
            Vector3 direction = nearestCoin.transform.position - transform.position;
            direction.y = 0;

            if (direction != Vector3.zero)
            {
                Quaternion targetRotation = Quaternion.LookRotation(direction);
                transform.rotation = Quaternion.Slerp(transform.rotation, targetRotation, Time.deltaTime * rotationSpeed);
            }
        }
        else
        {
        }
    }

    GameObject FindNearestCoin()
    {
        GameObject[] coins = GameObject.FindGameObjectsWithTag(targetTag);
        GameObject closest = null;
        float distance = Mathf.Infinity;
        Vector3 position = transform.position;

        foreach (GameObject coin in coins)
        {
            float curDistance = (coin.transform.position - position).sqrMagnitude;
            if (curDistance < distance)
            {
                closest = coin;
                distance = curDistance;
            }
        }
        return closest;
    }
}