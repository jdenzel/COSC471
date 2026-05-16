using System.Collections;
using System.Collections.Generic;
using UnityEngine;

public class CameraFollow : MonoBehaviour {

	public Transform carTransform;
	
	[Header("Camera Offset")]
	public float distance = 5.5f;     // Distance behind the car
	public float height = 2.2f;       // Height above the car
	public float heightOffset = 1.0f; // Target look elevation (looks slightly above the bumper)
	
	[Header("Smoothing")]
	[Range(1, 10)]
	public float followSpeed = 4;
	[Range(1, 10)]
	public float lookSpeed = 5;

	void FixedUpdate()
	{
		if (carTransform == null) return;

		// 1. Calculate Target Position
		// Start at the car, move backwards exactly 'distance' units opposite to where it's facing
		Vector3 targetPos = carTransform.position - (carTransform.forward * distance);
		// Add the 'height' height to float above it
		targetPos += Vector3.up * height;

		// Smoothly lerp towards that target point
		transform.position = Vector3.Lerp(transform.position, targetPos, followSpeed * Time.deltaTime);

		// 2. Calculate Target Rotation
		// Tell the camera to look slightly above the center of the car
		Vector3 targetLookAt = carTransform.position + (Vector3.up * heightOffset);
		Vector3 lookDirection = targetLookAt - transform.position;
		
		// Smoothly rotate the camera
		Quaternion targetRot = Quaternion.LookRotation(lookDirection, Vector3.up);
		transform.rotation = Quaternion.Lerp(transform.rotation, targetRot, lookSpeed * Time.deltaTime);
	}
}
